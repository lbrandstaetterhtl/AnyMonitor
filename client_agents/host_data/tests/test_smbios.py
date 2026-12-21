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


# Independent fixtures for the 36 additional structure types. Offsets are from DSP0134 3.10.
NEW = {
    5: ('legacy_memory_controllers', table(5,18,0x500,[(8,'B',5),(14,'B',1),(15,'H',0x600),(17,'B',4)])),
    6: ('legacy_memory_modules', table(6,12,0x600,[(4,'B',1),(6,'B',70),(9,'B',5),(10,'B',0x7E)],['SIMM0'])),
    8: ('port_connectors', table(8,9,0x800,[(4,'B',1),(5,'B',12),(6,'B',2),(7,'B',18),(8,'B',16)],['Internal','USB'])),
    9: ('system_slots', table(9,29,0x900,[(4,'B',1),(5,'B',0xA5),(6,'B',0x0D),(7,'B',3),(9,'H',3),(13,'H',1),(15,'B',2),(16,'B',0x18),(17,'B',8),(18,'B',1),(19,'H',2),(21,'B',3),(22,'B',0x20),(23,'B',4),(24,'B',4),(25,'B',13),(26,'H',1250),(28,'B',4)],['PCIe'])),
    10: ('legacy_onboard_devices', table(10,8,0xA00,[(4,'B',0x85),(5,'B',1),(6,'B',7),(7,'B',2)],['LAN','Sound'])),
    11: ('oem_strings', table(11,5,0xB00,[(4,'B',2)],['OEM 1','OEM 2'])),
    12: ('system_configuration_options', table(12,5,0xC00,[(4,'B',1)],['Option'])),
    13: ('firmware_languages', table(13,22,0xD00,[(4,'B',2),(5,'B',1),(21,'B',2)],['enUS','deAT'])),
    14: ('group_associations', table(14,11,0xE00,[(4,'B',1),(5,'B',4),(6,'H',0x400),(8,'B',17),(9,'H',0x1100)],['Group'])),
    15: ('system_event_logs', table(15,27,0xF00,[(4,'H',256),(10,'B',3),(11,'B',1),(16,'I',0x1234),(20,'B',1),(21,'B',2),(22,'B',2),(23,'4s',bytes([1,2,3,4]))])),
    16: ('physical_memory_arrays', table(16,23,0x1000,[(4,'B',3),(5,'B',3),(6,'B',5),(7,'I',0x80000000),(13,'H',4),(15,'Q',128*1024**3)])),
    18: ('memory_errors_32', table(18,23,0x1200,[(4,'B',3),(5,'B',2),(6,'B',3),(11,'I',0x80000000),(15,'I',0x12345678),(19,'I',4096)])),
    19: ('memory_array_mapped_addresses', table(19,31,0x1300,[(4,'I',0xFFFFFFFF),(8,'I',0xFFFFFFFF),(12,'H',0x1000),(14,'B',2),(15,'Q',0x100000000),(23,'Q',0x1FFFFFFFF)])),
    20: ('memory_device_mapped_addresses', table(20,19,0x1400,[(4,'I',1),(8,'I',1023),(12,'H',0x1100),(14,'H',0x1300),(16,'B',1),(17,'B',255),(18,'B',1)])),
    21: ('pointing_devices', table(21,7,0x1500,[(4,'B',7),(5,'B',0xA2),(6,'B',3)])),
    22: ('batteries', table(22,26,0x1600,[(4,'B',1),(5,'B',2),(8,'B',3),(9,'B',6),(10,'H',5000),(12,'H',11400),(15,'B',255),(21,'B',10)],['Internal','Maker','Battery'])),
    23: ('system_reset', table(23,13,0x1700,[(4,'B',0x2B),(5,'H',0xFFFF),(7,'H',3),(9,'H',10),(11,'H',2)])),
    24: ('hardware_security', table(24,5,0x1800,[(4,'B',0xD2)])),
    25: ('system_power_controls', table(25,9,0x1900,[(4,'B',0x12),(5,'B',0x21),(6,'B',0x23),(7,'B',0x15),(8,'B',0)])),
    26: ('voltage_probes', table(26,22,0x1A00,[(4,'B',1),(5,'B',0x67),(6,'H',1500),(8,'H',900),(10,'H',10),(12,'H',5),(14,'H',20),(20,'H',1200)],['Voltage'])),
    27: ('cooling_devices', table(27,15,0x1B00,[(4,'H',0x1C00),(6,'B',0x63),(7,'B',1),(12,'H',1500),(14,'B',1)],['Fan'])),
    28: ('temperature_probes', table(28,22,0x1C00,[(4,'B',1),(5,'B',0x63),(6,'H',900),(8,'H',0x8000),(10,'H',100),(20,'H',425)],['CPU'])),
    29: ('current_probes', table(29,20,0x1D00,[(4,'B',1),(5,'B',0x63),(6,'H',3000)],['Current'])),
    30: ('remote_access', table(30,6,0x1E00,[(4,'B',1),(5,'B',3)],['Remote'])),
    32: ('system_boot', table(32,13,0x2000,[(10,'B',128),(11,'B',0xAB),(12,'B',0xCD)])),
    33: ('memory_errors_64', table(33,31,0x2100,[(4,'B',3),(11,'Q',0x8000000000000000),(19,'Q',0xFFFFFFFFFFFFFFFF),(27,'I',0x80000000)])),
    34: ('management_devices', table(34,11,0x2200,[(4,'B',1),(5,'B',3),(6,'I',0x12345678),(10,'B',3)],['Controller'])),
    35: ('management_device_components', table(35,11,0x2300,[(4,'B',1),(5,'H',0x2200),(7,'H',0x1C00),(9,'H',0x2400)],['Thermal'])),
    36: ('management_device_thresholds', table(36,16,0x2400,[(4,'H',0x8000),(6,'H',500),(8,'H',100),(10,'H',600),(12,'H',0),(14,'H',700)])),
    37: ('memory_channels', table(37,13,0x2500,[(4,'B',3),(5,'B',8),(6,'B',2),(7,'B',4),(8,'H',0x1100),(10,'B',4),(11,'H',0x1101)])),
    38: ('ipmi_devices', table(38,18,0x2600,[(4,'B',1),(5,'B',0x20),(6,'B',0x42),(7,'B',0xFF),(8,'Q',0xFEDCBA9876543210),(16,'B',1),(17,'B',9)])),
    39: ('power_supplies', table(39,22,0x2700,[(5,'B',1),(6,'B',2),(7,'B',3),(12,'H',750),(14,'H',0x1582),(16,'H',0x1A00),(18,'H',0x1B00),(20,'H',0x1D00)],['Location','PSU','Manufacturer'])),
    40: ('additional_information', table(40,18,0x2800,[(4,'B',2),(5,'B',6),(6,'H',0x400),(8,'B',6),(9,'B',1),(10,'B',0xAA),(11,'B',7),(12,'H',0x1100),(14,'B',18),(15,'B',2),(16,'H',0x1234)],['Extra CPU','Extra RAM'])),
    41: ('onboard_devices', table(41,11,0x2900,[(4,'B',1),(5,'B',0x85),(6,'B',1),(7,'H',2),(9,'B',3),(10,'B',0x18)],['LAN'])),
    45: ('firmware_inventory', table(45,28,0x2D00,[(4,'B',1),(5,'B',2),(10,'B',3),(12,'Q',1048576),(20,'H',3),(22,'B',4),(23,'B',2),(24,'H',0x400),(26,'H',0x4300)],['Firmware','1.2','Maker'])),
    46: ('string_properties', table(46,9,0x2E00,[(4,'H',1),(6,'B',1),(7,'H',0x900)],['Path']))
}
ALL_EXTENDED = ALL[:-len(END)] + b''.join(record for key, record in NEW.values()) + END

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
        assert d['metadata']['smbios']['supported_types']==[0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 43, 45, 46]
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
    # All new types, all detail levels and all JSON entry shapes.
    for detail in range(3):
        d=get(ALL_EXTENDED,detail)
        for kind,(key,record) in NEW.items():
            value=d[key]
            entry=value[0] if isinstance(value,list) else value
            assert list(entry)==['default','detailed','full'][:detail+1],(kind,key,entry)
        assert len(d['metadata']['smbios']['supported_types'])==44
    def entry(key,level):
        value=d[key]
        return (value[0] if isinstance(value,list) else value)[level]
    assert entry('legacy_memory_controllers','default')['maximum_module_size_bytes']==32*1024**2
    assert entry('legacy_memory_controllers','full')['memory_module_handles']==[0x600]
    assert entry('legacy_memory_modules','default')['installed_size_bytes']==32*1024**2
    assert entry('legacy_memory_modules','detailed')['enabled_size_bytes']==0
    assert entry('port_connectors','default')['external_reference_designator']=='USB'
    assert entry('system_slots','full')['peer_groups'][0]=={'segment_group':2,'bus_number':3,'device_function_raw':0x20,'data_bus_width':4}
    assert entry('system_slots','full')['slot_pitch_hundredth_mm']==1250
    assert entry('system_slots','full')['slot_height']==4
    assert entry('legacy_onboard_devices','detailed')['devices'][0]['description']=='LAN'
    assert entry('legacy_onboard_devices','detailed')['devices'][1]['enabled']==0
    assert entry('oem_strings','detailed')['strings']==['OEM 1','OEM 2']
    assert entry('firmware_languages','default')['current_language']=='deAT'
    assert entry('group_associations','full')['items']==[{'type':4,'handle':0x400},{'type':17,'handle':0x1100}]
    assert entry('system_event_logs','full')['descriptors'][1]['raw_bytes']==[3,4]
    assert entry('physical_memory_arrays','default')['maximum_capacity_bytes']==128*1024**3
    assert entry('memory_errors_32','detailed')['memory_array_error_address_bytes']==-1
    assert entry('memory_array_mapped_addresses','default')['starting_address_bytes']==0x100000000
    assert entry('memory_array_mapped_addresses','default')['ending_address_bytes']==0x1FFFFFFFF
    assert entry('memory_device_mapped_addresses','default')['ending_address_bytes']==1024*1024-1
    assert entry('batteries','default')['design_capacity_mwh']==50000
    assert entry('system_reset','default')['reset_count']==-1
    assert entry('hardware_security','default')['power_on_password_status']==-1
    assert entry('voltage_probes','default')['nominal_value_mv']==1200
    assert entry('cooling_devices','default')['nominal_speed_rpm']==1500
    assert entry('temperature_probes','detailed')['minimum_value_tenth_c_raw']==-1
    assert entry('current_probes','default')['nominal_value_ma']==-2
    assert entry('system_boot','detailed')['additional_data']==[0xAB,0xCD]
    assert entry('memory_errors_64','detailed')['memory_array_error_address_bytes']==-1
    assert entry('memory_errors_64','detailed')['device_error_address_bytes']==-3
    assert entry('memory_channels','full')['devices'][1]['handle']==0x1101
    assert entry('ipmi_devices','full')['base_address_raw']=='0xfedcba9876543210'
    assert entry('power_supplies','default')['max_power_capacity_w']==750
    assert entry('additional_information','detailed')['entries'][1]['value_bytes']==[0x34,0x12]
    assert entry('onboard_devices','default')['enabled']==1
    assert entry('firmware_inventory','full')['associated_component_handles']==[0x400,0x4300]
    assert entry('string_properties','default')['property_value']=='Path'
    # Optional singleton tables are null when absent, and duplicates are rejected.
    absent=get(BIOS+SYSTEM+END)
    for kind in (23,24,25,32):
        key,record=NEW[kind]
        assert absent[key] is None
        reject(BIOS+SYSTEM+record+new_handle(record,0x8000+kind)+END)
    # Variable record boundaries and old fixed-prefix structures.
    for malformed in (table(5,15,5,[(14,'B',1)]),table(9,19,9,[(18,'B',2)]),
                      table(10,5,10),table(14,6,14),table(15,23,15,[(21,'B',1),(22,'B',2)]),
                      table(37,7,37,[(6,'B',1)]),table(40,11,40,[(4,'B',1),(5,'B',255)]),
                      table(45,24,45,[(23,'B',1)])):
        reject(BIOS+SYSTEM+malformed+END)
    old=get(BIOS+SYSTEM+table(16,15,16,[(7,'I',64*1024**2)])+table(22,16,22,[(10,'H',4000)])+table(9,12,9)+END,version=(2,1))
    assert old['physical_memory_arrays'][0]['default']['maximum_capacity_bytes']==64*1024**3
    assert old['batteries'][0]['default']['design_capacity_mwh']==4000
    assert old['system_slots'][0]['full']['peer_groups'] is None
    # Multiple entries in arrays and repeated parse/free with the same library.
    for i in range(3):
        record=NEW[22][1]
        assert len(get(BIOS+SYSTEM+record+new_handle(record,0x1601)+END)['batteries'])==2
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
    set_fixture(ALL_EXTENDED)
    subprocess.run([str(exe),'--detail','full','-o',str(output)],check=True)
    assert json.loads(output.read_text())['processors'][0]['default']['core_count']==256
    set_fixture(BIOS+BIOS+SYSTEM+END)
    assert subprocess.run([str(exe),'--detail','full','-o',str(output)]).returncode==5
    set_fixture(BIOS+SYSTEM+table(3,21,3,[(19,'B',255),(20,'B',255)])+END)
    assert subprocess.run([str(exe),'--detail','full','-o',str(output)]).returncode==5
    if os.environ.get('HOST_DATA_TEST_SAMPLE'):
        set_fixture(ALL_EXTENDED)
        assert lib.SMBIOS_JSON_get_parsed_data_and_convert_export_to_json(os.fsencode(os.environ['HOST_DATA_TEST_SAMPLE']),2)==0
print(f'All fixture tests passed ({compiler}); CLI ASan/UBSan checks passed.')
