"""Synthetic SMBIOS fixtures; run python3 tests/test_smbios.py [gcc|clang]."""
from pathlib import Path
import ctypes as C
import json
import os
import struct
import subprocess
import sys
import tempfile

ROOT = Path(__file__).resolve().parents[1]

def table(kind, length, handle, values=(), strings=()):
    raw = bytearray(length)
    struct.pack_into('<BBH', raw, 0, kind, length, handle)
    for offset, fmt, value in values:
        struct.pack_into('<' + fmt, raw, offset, value)
    return bytes(raw) + (b'\0'.join(s.encode() for s in strings) + b'\0\0' if strings else b'\0\0')

END = table(127, 4, 0xFFFF)
BIOS = table(0, 26, 0, [(4,'B',1),(5,'B',2),(8,'B',3),(9,'B',255),(10,'Q',(1<<63)|(1<<11)),(18,'B',1),(19,'B',8),(20,'B',1),(21,'B',2),(22,'B',255),(23,'B',255),(24,'H',32)], ['Vendor','1.2','01/01/2026'])
SYSTEM = table(1, 27, 0x100, [(4,'B',1),(5,'B',2),(6,'B',3),(7,'B',4),(8,'16s',bytes.fromhex('33221100554477668899aabbccddeeff')),(24,'B',6),(25,'B',5),(26,'B',6)], ['Maker','Model','V1','Serial','SKU','Family'])
BOARD = table(2, 19, 0x200, [(4,'B',1),(5,'B',2),(10,'B',4),(11,'H',0x300),(13,'B',10),(14,'B',2),(15,'H',0x400),(17,'H',0x401)], ['Board maker','Board model'])
CHASSIS = table(3, 27, 0x300, [(4,'B',1),(5,'B',0x89),(19,'B',1),(20,'B',3),(21,'B',0x84),(22,'B',1),(23,'B',2),(24,'B',2),(25,'B',1),(26,'B',10)], ['Case maker','Chassis SKU'])
CPU = table(4, 51, 0x400, [(4,'B',1),(5,'B',3),(6,'B',0xFE),(7,'B',2),(8,'8s',bytes.fromhex('1234567890abcdef')),(16,'B',3),(17,'B',0x8C),(18,'H',100),(20,'H',5000),(22,'H',4000),(24,'B',0x41),(25,'B',0xFF),(26,'H',0x700),(28,'H',0xFFFF),(30,'H',0xFFFF),(35,'B',0xFF),(36,'B',0xFF),(37,'B',0xFF),(40,'H',0x101),(42,'H',256),(44,'H',256),(46,'H',512),(48,'H',384),(50,'B',4)], ['CPU0','CPU maker','CPU model','Socket X'])
CPU_EMPTY = table(4, 26, 0x401, [(4,'B',1)], ['CPU1'])
CACHE = table(7, 27, 0x700, [(4,'B',1),(5,'H',2),(7,'H',0xFFFF),(9,'H',0xFFFF),(17,'B',5),(19,'I',0x80010000),(23,'I',0x80010000)], ['L3'])
RAM = table(17, 100, 0x1100, [(12,'H',0x7FFF),(16,'B',1),(18,'B',0x22),(21,'H',5600),(28,'I',32768),(32,'H',5600)], ['DIMM A'])
TPM = table(43, 31, 0x4300, [(4,'4s',b'IFX\0'),(8,'B',2),(9,'B',0),(10,'I',0xFFFFFFFF),(14,'I',0x80000000),(18,'B',1),(19,'Q',(1<<63)|8)], ['TPM'])
ALL = BIOS + SYSTEM + BOARD + CHASSIS + CPU + CPU_EMPTY + CACHE + RAM + TPM + END

compiler = sys.argv[1] if len(sys.argv)>1 else 'gcc'
with tempfile.TemporaryDirectory() as temp:
    tmp = Path(temp)
    sources = list((ROOT/'src/hardware/smbios').glob('*.c')) + list((ROOT/'src/hardware/smbios/type_functions').glob('*.c')) + list((ROOT/'src/output/json').glob('*.c')) + list((ROOT/'src/output/json/smbios').glob('*.c')) + list((ROOT/'src/shared').glob('*.c')) + [ROOT/'tests/smbios_fixture_backend.c']
    flags = ['-std=c11','-Wall','-Wextra','-Werror','-g']
    library = tmp/'libfixture.so'
    subprocess.run([compiler,*flags,'-shared','-fPIC',*map(str,sources),'-o',str(library)],check=True)
    lib = C.CDLL(str(library))
    lib.SMBIOS_get_parsed_data.argtypes=[C.POINTER(C.c_void_p),C.c_int]
    lib.SMBIOS_get_parsed_data.restype=C.c_int
    lib.SMBIOS_destroy_parsed_data.argtypes=[C.c_void_p]
    lib.SMBIOS_destroy_parsed_data.restype=None
    lib.SMBIOS_JSON_convert_and_export_parsed_data_to_json.argtypes=[C.c_char_p,C.c_void_p]
    lib.SMBIOS_JSON_convert_and_export_parsed_data_to_json.restype=C.c_int
    lib.SMBIOS_JSON_get_parsed_data_and_convert_export_to_json.argtypes=[C.c_char_p,C.c_int]
    lib.SMBIOS_JSON_get_parsed_data_and_convert_export_to_json.restype=C.c_int
    lib.SMBIOS_JSON_convert_and_add_parsed_data_to_json.argtypes=[C.c_void_p,C.c_void_p]
    lib.SMBIOS_JSON_convert_and_add_parsed_data_to_json.restype=C.c_int
    fixture=tmp/'fixture.bin'; output=tmp/'output.json'; os.environ['HOST_DATA_FIXTURE']=str(fixture)
    def set_fixture(data,version=(3,10)):
        fixture.write_bytes(bytes(version)+data)
    def get(data,detail=2,version=(3,10)):
        set_fixture(data,version)
        assert lib.SMBIOS_JSON_get_parsed_data_and_convert_export_to_json(os.fsencode(output),detail)==0
        return json.loads(output.read_text())
    def reject(data,expected=5):
        set_fixture(data)
        p=C.c_void_p(42)
        assert lib.SMBIOS_get_parsed_data(C.byref(p),2)==expected
        assert p.value is None
    keys=['bios','system','baseboards','chassis','processors','caches','memory_devices','tpm_devices']
    for detail in range(3):
        d=get(ALL,detail)
        assert d['metadata']['smbios']['supported_types']==[0,1,2,3,4,7,17,43]
        for k in keys:
            entries=d[k] if isinstance(d[k],list) else [d[k]]
            assert entries
            for entry in entries:
                assert list(entry)==['default','detailed','full'][:detail+1],(k,entry)
        assert len(d['processors'])==2
    assert d['bios']['detailed']['rom_size_bytes']==32*1024**2
    assert d['bios']['full']['characteristics']=='0x8000000000000800'
    assert d['system']['detailed']['uuid']=='00112233-4455-6677-8899-aabbccddeeff'
    assert d['baseboards'][0]['full']['contained_object_handles']==[0x400,0x401]
    assert d['chassis'][0]['default']['chassis_type']=='LAPTOP'
    assert d['chassis'][0]['detailed']['sku_number']=='Chassis SKU'
    assert d['chassis'][0]['full']['contained_elements'][0]['raw_bytes']==[0x84,1,2]
    assert d['chassis'][0]['full']['rack_height']==10
    cpu=d['processors'][0]
    assert cpu['default']['core_count']==256 and cpu['default']['thread_count']==512
    assert cpu['detailed']['processor_family']==257 and cpu['detailed']['thread_enabled']==384
    assert cpu['detailed']['voltage_mv']==1200 and cpu['full']['l1_cache_handle']==0x700
    assert d['processors'][1]['default']['installed_state']==0 and d['processors'][1]['default']['core_count']==-2
    assert d['caches'][0]['default']['installed_size_bytes']==4*1024**3
    assert d['memory_devices'][0]['default']['capacity_bytes']==32*1024**3
    assert d['tpm_devices'][0]['default']['vendor_id']=='IFX' and d['tpm_devices'][0]['detailed']['firmware_version_1']==0xFFFFFFFF
    assert d['tpm_devices'][0]['full']['characteristics']=='0x8000000000000008'
    # Old table layouts, both UUID order conventions, no optional types.
    oldbios=table(0,18,0,[(9,'B',15)])
    oldsystem=table(1,8,1)
    old=get(oldbios+oldsystem+END,version=(2,0))
    assert old['bios']['default']['uefi_supported']==-2 and old['bios']['detailed']['rom_size_bytes']==1024**2
    assert old['system']['detailed']['uuid'] is None
    assert all(old[k]==[] for k in keys[2:])
    assert get(BIOS+SYSTEM+END,version=(2,5))['system']['detailed']['uuid']=='33221100-5544-7766-8899-aabbccddeeff'
    for bad_uuid in (bytes(16),b'\xff'*16):
        s=table(1,27,1,[(8,'16s',bad_uuid)])
        assert get(BIOS+s+END)['system']['detailed']['uuid'] is None
    # Legacy count 255 is valid when the extended count is absent.
    legacy_cpu=table(4,38,0x400,[(24,'B',0x41),(35,'B',255),(36,'B',255),(37,'B',255)])
    assert get(BIOS+SYSTEM+legacy_cpu+END,version=(3,0))['processors'][0]['default']['core_count']==255
    legacy_rom=table(0,18,0,[(9,'B',255)])
    assert get(legacy_rom+oldsystem+END,version=(2,0))['bios']['detailed']['rom_size_bytes']==-1
    old_chassis=get(BIOS+SYSTEM+CHASSIS+END,version=(3,8))['chassis'][0]
    assert old_chassis['detailed']['sku_number']=='Chassis SKU' and old_chassis['full']['rack_type']==-2
    unsupported_tpm=table(43,31,0x4300,[(19,'Q',4)])
    assert get(BIOS+SYSTEM+unsupported_tpm+END)['tpm_devices'][0]['detailed']['configurable_via_firmware_update']==-1
    # Multiple devices are allowed (including TPM); duplicate/missing required singleton is not.
    def new_handle(record,handle):
        return record[:2]+struct.pack('<H',handle)+record[4:]
    multi=get(BIOS+SYSTEM+BOARD+new_handle(BOARD,0x201)+CHASSIS+new_handle(CHASSIS,0x301)+TPM+new_handle(TPM,0x4301)+END)
    assert all(len(multi[k])==2 for k in ('baseboards','chassis','tpm_devices'))
    for bad in (BIOS+BIOS+SYSTEM+END, BIOS+SYSTEM+SYSTEM+END, BIOS+END, SYSTEM+END,
                BIOS+SYSTEM+table(2,15,2,[(14,'B',2)])+END,
                BIOS+SYSTEM+table(3,21,3,[(19,'B',1),(20,'B',3)])+END,
                BIOS+SYSTEM+table(4,8,4)+END):
        reject(bad)
    reject(BIOS+SYSTEM+table(3,23,3,[(19,'B',1),(20,'B',2)])+END)
    reject(BIOS+SYSTEM+table(3,20,3,[(19,'B',1)])+END)
    reject(BIOS+SYSTEM,9) # missing end marker
    # Separate low-level read and export: retain ownership until explicit destroy.
    set_fixture(ALL)
    p=C.c_void_p()
    assert lib.SMBIOS_get_parsed_data(C.byref(p),2)==0 and p.value
    try:
        for i in range(2):
            assert lib.SMBIOS_JSON_convert_and_export_parsed_data_to_json(os.fsencode(output),p)==0
            assert json.loads(output.read_text())['system']['default']['product_name']=='Model'
        assert lib.SMBIOS_JSON_convert_and_add_parsed_data_to_json(None,p)==1
    finally:
        lib.SMBIOS_destroy_parsed_data(p)
    # Run same sources as CLI with address/undefined sanitizer (no shared-library loading issue).
    exe=tmp/'fixture_cli'
    subprocess.run([compiler,*flags,'-fsanitize=address,undefined','-fno-omit-frame-pointer','-no-pie',*map(str,sources),str(ROOT/'test_smbios.c'),'-o',str(exe)],check=True)
    set_fixture(ALL)
    subprocess.run([str(exe),'--detail','full','-o',str(output)],check=True)
    assert json.loads(output.read_text())['processors'][0]['default']['core_count']==256
    set_fixture(BIOS+BIOS+SYSTEM+END)
    assert subprocess.run([str(exe),'--detail','full','-o',str(output)]).returncode==5
    set_fixture(BIOS+SYSTEM+table(3,21,3,[(19,'B',255),(20,'B',255)])+END)
    assert subprocess.run([str(exe),'--detail','full','-o',str(output)]).returncode==5
    if os.environ.get('HOST_DATA_TEST_SAMPLE'):
        set_fixture(ALL)
        assert lib.SMBIOS_JSON_get_parsed_data_and_convert_export_to_json(os.fsencode(os.environ['HOST_DATA_TEST_SAMPLE']),2)==0
print(f'All fixture tests passed ({compiler}); CLI ASan/UBSan checks passed.')
