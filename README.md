# AnyMonitor

Monitoring-API in Rust: prüft Hosts in festen Intervallen per **ICMP**, **TCP** oder **HTTP** und nimmt **Heartbeats** von Agents entgegen. Ergebnisse, Verlauf und Logs sind über eine REST-API und eine eingebaute Web-Oberfläche abrufbar.

Gebaut mit [Axum](https://github.com/tokio-rs/axum) und [Tokio](https://tokio.rs). Jeder Monitor läuft als eigener Tokio-Task. Agents und Monitore werden in einer SQLite-Datei gespeichert und überleben einen Neustart.

## Funktionen

- **Strategien:** ICMP (Ping), TCP (Port offen?), HTTP (Statuscode), Heartbeat (Agent meldet sich)
- **Monitore steuern:** starten, pausieren, fortsetzen, stoppen
- **Persistenz:** Agents und Monitore in SQLite; nach einem Neustart laufen alle nicht pausierten Monitore weiter
- **Verlauf:** die letzten 100 Ergebnisse pro Monitor (nur im Arbeitsspeicher)
- **Agents:** Registrierung über MAC-Adresse, eigenes Token pro Agent (gespeichert als SHA-256-Hash), Löschen über Token
- **Eingabeprüfung:** Grenzen für Intervall, Timeout, MAC, Token, Hostname und HTTP-Pfad
- **Fehlerantworten mit Text:** jede Fehlerantwort hat einen JSON-Body `{"error": "…"}`
- **Logging:** Runtime-Log des Servers, eigenes DB-Log, optional ein Log pro Monitor
- **Status:** Laufzeit, RAM, CPU, Anzahl laufender Loops, registrierter Agents und Monitore
- **Absicherung:** API-Key für alle Admin-Endpoints, Vergleich von Key und Token in konstanter Zeit
- **Web-UI** unter `/ui` mit Monitorliste, Verlauf, Log-Ansicht, Agent-Registrierung und Test-Suite
- **Graceful Shutdown:** Strg+C bzw. SIGTERM beendet alle Loops und wartet auf sie
- **Python-Agent** mit JSON-Schema-Prüfung und Build-Skripten für eine eigenständige `.exe`

## Projektstruktur

```
AnyMonitor/
├── api/                        # Server (Binary)
│   └── src/
│       ├── main.rs             # Start, Laden aus der DB, Shutdown
│       ├── router.rs           # Routen und Handler
│       ├── app_state.rs        # gemeinsamer Zustand, Monitore und Agents verwalten
│       ├── monitor.rs          # Strategien, Checks, Loops, Ergebnis-Typen
│       ├── requests.rs         # Request-Bodies und ihre Grenzen
│       ├── errors.rs           # Fehler-Enum → Statuscode + JSON-Body, Log-Trait
│       ├── db.rs               # SQLite-Zugriff
│       └── static/index.html   # Web-UI
├── helpers/                    # Bibliothek: Config und Logger
└── client_agents/
    ├── v1/                     # aktueller Python-Agent
    │   ├── main.py
    │   ├── protocol/           # JSON-Schemas für Requests und Config
    │   └── python/             # APIs, Models, Utils, Build- und Start-Skripte
    └── minimum/                # alte Einzeldatei-Agents (nicht mehr kompatibel)
```

## Voraussetzungen

- Rust (stable) mit Cargo
- Für **ICMP**: Rechte für Raw Sockets
  - Windows: Server als Administrator starten
  - Linux: als root oder mit `sudo setcap cap_net_raw+ep target/release/api`
- Für den Agent: Python 3.10 oder neuer

## Starten

```bash
cargo run -p api
```

Beim ersten Start legt der Server eine `config.json` mit **leerem API-Key** an. Damit lehnt er jeden Admin-Request mit 401 ab. Trag also zuerst einen Key ein (siehe unten) und starte den Server neu.

Danach erreichst du:

- die API unter `http://127.0.0.1:8000`
- die Web-UI unter `http://127.0.0.1:8000/ui` (API-Key oben rechts eintragen)

## Konfiguration

Die Config liegt hier und wird beim ersten Start mit Standardwerten erzeugt:

| System | Pfad |
| --- | --- |
| Windows | `%PROGRAMDATA%\AnyMonitor\config.json` |
| Linux | `/etc/anymonitor/config.json` |

```json
{
  "runtime_log_file": "C:\\ProgramData\\AnyMonitor\\runtime.log",
  "monitor_log_dir": "C:\\ProgramData\\AnyMonitor\\monitors",
  "address": "127.0.0.1",
  "port": 8000,
  "api_key": "hier-einen-langen-zufaelligen-key-eintragen",
  "db_file": "C:\\ProgramData\\AnyMonitor\\anymonitor.db",
  "db_log_file": "C:\\ProgramData\\AnyMonitor\\db.log"
}
```

| Feld | Bedeutung |
| --- | --- |
| `runtime_log_file` | Log des Servers (Start, Requests, Fehler, Shutdown) |
| `monitor_log_dir` | Ordner für die Log-Dateien der einzelnen Monitore |
| `address` | IPv4-Adresse, auf der der Server lauscht; `0.0.0.0` für alle Netzwerkkarten |
| `port` | Port des Servers |
| `api_key` | Key für den Header `x-api-key`; leer = alle Admin-Requests werden abgelehnt |
| `db_file` | SQLite-Datei mit Agents und Monitoren |
| `db_log_file` | Log für Datenbankfehler |

Alle Felder sind Pflicht. Eine `config.json` aus einer älteren Version ohne `db_file` oder `db_log_file` lässt den Server nicht starten: Feld ergänzen oder die Datei löschen, sie wird neu angelegt.

Der Standardwert für `db_file` ist `anymonitor.db` im **Arbeitsverzeichnis** beim ersten Start. Als Windows-Dienst ist das `C:\Windows\System32`. Wer einen festen Ort will, trägt ihn in der Config ein.

Neben der `.db` legt SQLite `-wal`- und `-shm`-Dateien an. Zum Sichern alle drei zusammen kopieren oder den Server vorher beenden.

## API

Alle Admin-Endpoints erwarten den Header `x-api-key`. Request-Bodies sind JSON mit `Content-Type: application/json`.

| Methode | Pfad | Auth | Zweck |
| --- | --- | --- | --- |
| GET | `/` | – | Lebenszeichen, `{"message": "OK"}` |
| GET | `/ui` | – | Web-Oberfläche |
| GET | `/status` | API-Key | Laufzeit, RAM, CPU, Anzahl Loops, Agents und Monitore |
| POST | `/monitor/start` | API-Key | Monitor anlegen, gibt `id` zurück |
| DELETE | `/monitor/stop/{id}` | API-Key | Monitor stoppen und löschen |
| POST | `/monitor/pause/{id}` | API-Key | Monitor anhalten |
| POST | `/monitor/resume/{id}` | API-Key | Monitor fortsetzen |
| GET | `/monitor/info/{id}` | API-Key | Daten eines Monitors |
| GET | `/monitor/info/all` | API-Key | Daten aller Monitore |
| GET | `/monitor/history/{id}` | API-Key | letzte 100 Ergebnisse |
| GET | `/monitor/log/{id}` | API-Key | Log-Datei des Monitors als Text |
| POST | `/agent/register` | API-Key | Agent registrieren, gibt `id` zurück |
| POST | `/agent/heartbeat` | Agent-Token + API-Key | Heartbeat eines Agents |
| DELETE | `/agent/delete/{id}` | Agent-Token + API-Key | Agent und seinen Heartbeat-Monitor löschen |

### Monitor starten

Das Ziel steckt in der Strategie, ein eigenes `target`-Feld gibt es nicht.

```bash
curl -X POST http://127.0.0.1:8000/monitor/start \
  -H "Content-Type: application/json" \
  -H "x-api-key: <API-KEY>" \
  -d '{"strategy":{"tcp":{"ip":"192.168.1.10","port":443}},"interval_sec":10,"timeout_ms":2000,"logging":true}'
```

```json
{ "message": "monitor started successfully", "id": "3f2a9c1e-5b7d-4e8a-9c21-7d4e5f6a8b90" }
```

| Feld | Regel |
| --- | --- |
| `strategy` | siehe Tabelle unten |
| `interval_sec` | 5 bis 3600 |
| `timeout_ms` | 100 bis 15000; bei Heartbeat die Toleranz zusätzlich zum Intervall |
| `logging` | Ergebnisse zusätzlich in eine Log-Datei schreiben |

### Strategien

| Strategie | `strategy` im Request | Online, wenn |
| --- | --- | --- |
| ICMP | `{"icmp": {"ip": "192.168.1.10"}}` | mindestens 1 von 3 Pings beantwortet |
| TCP | `{"tcp": {"ip": "192.168.1.10", "port": 443}}` | Verbindung zum Port klappt |
| HTTP | `{"http": {"ip": "192.168.1.10", "path": "/", "port": 80, "https": false}}` | Statuscode 200–399 |
| Heartbeat | `{"heartbeat": {"mac": "aa:bb:cc:dd:ee:ff"}}` | letzter Heartbeat höchstens `interval_sec` + `timeout_ms` her |

- **HTTP:** `path` muss mit `/` beginnen, darf nicht mit `//` beginnen, höchstens 255 Zeichen lang sein und nur druckbares ASCII enthalten. Query-Parameter sind erlaubt (`/health?full=1`). Redirects werden nicht verfolgt; ein 301 wird als 301 gemeldet.
- **Heartbeat:** setzt einen registrierten Agent mit dieser MAC voraus (sonst 404) und bekommt dieselbe `id` wie der Agent. Pro Agent ist nur ein Heartbeat-Monitor möglich (sonst 409).

### Fehlerantworten

Jede Fehlerantwort hat einen JSON-Body mit dem Grund:

```json
{ "error": "entry with id '3f2a9c1e-5b7d-4e8a-9c21-7d4e5f6a8b90' not found" }
```

Bei 500 steht dort nur `"internal server error"`; die Details stehen im Log. Ausnahme: Fehler, die Axum selbst erzeugt (ungültige UUID im Pfad, fehlender `Content-Type`, falsches JSON), kommen als Klartext.

| Code | Bedeutung |
| --- | --- |
| 400 | Wert außerhalb der Grenzen, ungültiger HTTP-Pfad, MAC nicht 12 Hex-Zeichen, IPv6-Aufrufer, ID ist keine UUID |
| 401 | API-Key oder Agent-Token fehlt oder ist falsch |
| 404 | Monitor, Agent oder Log-Datei nicht gefunden |
| 406 | Heartbeat abgelehnt: MAC passt nicht zum Monitor, oder Monitor ist pausiert |
| 409 | schon pausiert / nicht pausiert, MAC schon registriert, Heartbeat-Monitor existiert schon |
| 415 | `Content-Type` fehlt |
| 422 | Feld fehlt oder hat den falschen Typ |
| 500 | Datenbank- oder interner Fehler |

## Agents und Heartbeat

Ein Agent läuft auf dem überwachten Rechner und meldet sich regelmäßig beim Server. Erkannt wird er über seine MAC-Adresse. Der Server normalisiert MACs: `AA:BB:CC:DD:EE:FF`, `aa-bb-cc-dd-ee-ff` und `aabb.ccdd.eeff` gelten als dieselbe Adresse. Nach dem Normalisieren müssen genau 12 Hex-Zeichen übrig bleiben.

**Ablauf:**

1. **Registrieren:** `POST /agent/register` mit API-Key
   ```json
   { "hostname": "LNZPC042", "token": "<selbst erzeugtes Token, 32–100 Zeichen>", "mac": "aa:bb:cc:dd:ee:ff" }
   ```
   Antwort: `{"message": "agent registered successfully", "id": "…"}`. Die MAC muss eindeutig sein, der Hostname nicht (höchstens 50 Zeichen).
2. **Heartbeat-Monitor starten:** `POST /monitor/start` mit API-Key und `{"heartbeat": {"mac": "…"}}` als Strategie. Erst danach werden Heartbeats angenommen.
3. **Heartbeats senden:** alle `interval_sec` Sekunden `POST /agent/heartbeat` mit den Headern `x-agent-token: <Token>` und `x-api-key: <API-Key>`
   ```json
   { "id": "<id aus Schritt 1>", "mac": "aa:bb:cc:dd:ee:ff", "uptime": 86400, "agent_version": "0.0.1" }
   ```
   `agent_version` darf höchstens 10 Zeichen lang sein.

Agents und Monitore bleiben über einen Server-Neustart erhalten; der Agent muss sich danach nicht neu registrieren.

**Agent löschen:** `DELETE /agent/delete/{id}` mit `x-agent-token` und `x-api-key`. Löscht den Agent und stoppt seinen Heartbeat-Monitor. Ohne das Token des Agents ist kein Löschen möglich.

### Python-Agent (`client_agents/v1`)

Der Agent registriert sich beim ersten Start, startet seinen Heartbeat-Monitor, speichert ID, Token und MAC in einer Config-Datei und schickt danach im festen Takt Heartbeats. Jeder Request und die Config werden vor dem Senden bzw. nach dem Laden gegen ein JSON-Schema geprüft. Einzige Abhängigkeit ist `jsonschema`.

**Starten über die Skripte** (legen ein venv an und installieren die Abhängigkeiten):

```powershell
# Windows
.\client_agents\v1\python\scripts\run_windows.bat --host 127.0.0.1 --server_api_key <API-KEY>
```

```bash
# Linux
./client_agents/v1/python/scripts/run_linux.sh --host 127.0.0.1 --server_api_key <API-KEY>
```

**Oder direkt:**

```bash
cd client_agents/v1
python -m pip install -r python/requirements.txt
python main.py --host 127.0.0.1 --server_api_key <API-KEY>
```

| Argument | Standard | Bedeutung |
| --- | --- | --- |
| `--host` | `localhost` | Server; `127.0.0.1` vermeidet einen Umweg über IPv6 |
| `--port` | `8000` | Port des Servers |
| `--server_api_key` | `abc` | API-Key des Servers, immer angeben |
| `--config_file` | `agent_configV0.0.1.json` | Datei mit ID, Token, MAC und Einstellungen |
| `--log_file` | `agent_logV0.0.1.log` | Log-Datei des Agents |
| `--debug` | aus | ausführlicheres Log |

Intervall (Standard 10 s), Timeout (5000 ms) und Monitor-Logging stehen nach der Registrierung in der Config-Datei. Sie gelten für den Monitor nur, solange er noch nicht gestartet ist.

Bei 408, 429, 5xx oder Verbindungsfehlern versucht der Agent es im nächsten Intervall erneut. Bei anderen HTTP-Fehlern beendet er sich:

| Exit-Code | Phase |
| --- | --- |
| 0 | mit Strg+C beendet |
| 1 | Config oder Registrierung |
| 2 | Monitor-Start |
| 3 | Heartbeat |
| 10 | Initialisierung |
| 99 | unerwarteter Fehler |

**Als eigenständiges Programm bauen:** Unter `client_agents/v1/python/build` liegen Skripte für PyInstaller und Nuitka, jeweils für Windows und Linux.

Die alten Agents in `client_agents/minimum` senden die MAC als Dezimalzahl und werden vom aktuellen Server mit 400 abgelehnt.

## Einschränkungen

- **Verlauf nur im Arbeitsspeicher:** Nach einem Neustart beginnt der Verlauf jedes Monitors leer. Die Log-Dateien bleiben erhalten.
- **Pausieren eines Heartbeat-Monitors beendet den Agent:** Der Server lehnt Heartbeats an einen pausierten Monitor mit 406 ab, der Agent beendet sich daraufhin mit Exit-Code 3. Nach dem Fortsetzen muss der Agent neu gestartet werden.
- **Agent-Config verloren:** Ohne die Config-Datei kann sich der Agent nicht neu registrieren (MAC schon vergeben, 409), und ohne sein Token lässt er sich nicht löschen. Abhilfe derzeit nur über die Datenbank.
- **Monitor serverseitig gestoppt:** Der Agent bekommt bei jedem Heartbeat 404 und beendet sich; er startet seinen Monitor nicht selbst neu.
- **Keine Migrationen:** Eine Datenbank aus einer älteren Version behält ihr altes Schema. Dort ist der Hostname noch eindeutig, und eine Registrierung mit bekanntem Hostnamen gibt 500. Abhilfe: DB-Datei löschen.
- **Nur HTTP, kein TLS.** API-Key und Agent-Token gehen im Klartext übers Netz. Außerhalb eines vertrauenswürdigen Netzes nur hinter einem Reverse Proxy mit HTTPS betreiben.
- **Nur IPv4**, sowohl für Ziele als auch für Clients.
- **HTTPS-Checks gegen eine IP** schlagen an der Zertifikatsprüfung fehl, weil Zertifikate auf Hostnamen ausgestellt sind.
- **Keine Einschränkung der Ziele:** Wer den API-Key hat, kann den Server jedes Ziel prüfen lassen, auch im internen Netz.
- **Jeder Agent braucht den Admin-API-Key.** Wer die Startparameter oder die Umgebung eines Agent-Rechners lesen kann, kann alle Monitore steuern.
- **Keine Rate-Limits** und keine Obergrenze für die Anzahl der Monitore; Log-Dateien wachsen ohne Rotation.
