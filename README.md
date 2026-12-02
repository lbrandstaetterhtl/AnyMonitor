# AnyMonitor

Monitoring-API in Rust: prüft Hosts in festen Intervallen per **ICMP**, **TCP** oder **HTTP** und nimmt **Heartbeats** von Agents entgegen. Ergebnisse, Verlauf und Logs sind über eine REST-API und eine eingebaute Web-Oberfläche abrufbar.

Gebaut mit [Axum](https://github.com/tokio-rs/axum) und [Tokio](https://tokio.rs). Jeder Monitor läuft als eigener Tokio-Task.

## Funktionen

- **Strategien:** ICMP (Ping), TCP (Port offen?), HTTP (Statuscode), Heartbeat (Agent meldet sich)
- **Monitore steuern:** starten, pausieren, fortsetzen, stoppen
- **Verlauf:** die letzten 100 Ergebnisse pro Monitor
- **Agents:** Registrierung über Hostname und MAC-Adresse, eigenes Token pro Agent (gespeichert als SHA-256-Hash)
- **Logging:** optional pro Monitor in eine eigene Log-Datei, dazu ein Runtime-Log des Servers
- **Status:** Laufzeit, RAM, CPU, Anzahl laufender Loops des Servers, Anzahl regestrierter Agenten
- **Absicherung:** API-Key für alle Admin-Endpoints
- **Web-UI** unter `/ui` mit Monitorliste, Verlauf, Log-Ansicht, Agent-Registrierung und Fehler-Testsuite
- **Graceful Shutdown:** Strg+C bzw. SIGTERM beendet alle Loops sauber

## Projektstruktur

```
AnyMonitor/
├── api/                    # Server (Binary)
│   └── src/
│       ├── main.rs         # Start, AppState, Shutdown
│       ├── router.rs       # Routen und Handler
│       ├── app_state.rs    # gemeinsamer Zustand, Start/Stop/Pause von Monitoren, Agents
│       ├── monitor.rs      # Strategien, Checks, Loops, Ergebnis-Typen
│       ├── requests.rs     # Request-Bodies
│       ├── errors.rs       # Fehler-Enum → HTTP-Statuscodes
│       └── static/index.html  # Web-UI
├── helpers/                # Bibliothek: Config und Logger
└── service_agent.py        # Beispiel-Agent für Heartbeats (Python)
```

## Voraussetzungen

- Rust (stable) mit Cargo
- Für **ICMP**: Rechte für Raw Sockets
  - Windows: Server als Administrator starten
  - Linux: als root oder mit `sudo setcap cap_net_raw+ep target/release/api`
- Für den Beispiel-Agent: Python 3.10 oder neuer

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
  "api_key": "hier-einen-langen-zufaelligen-key-eintragen"
}
```

| Feld | Bedeutung |
| --- | --- |
| `runtime_log_file` | Log des Servers (Starts, Requests, Fehler) |
| `monitor_log_dir` | Ordner für die Log-Dateien der einzelnen Monitore |
| `address` | IPv4-Adresse, auf der der Server lauscht; `0.0.0.0` für alle Netzwerkkarten |
| `port` | Port des Servers |
| `api_key` | Key für den Header `x-api-key`; leer = alle Admin-Requests werden abgelehnt |

## API

Alle Admin-Endpoints erwarten den Header `x-api-key`. Request-Bodies sind JSON mit `Content-Type: application/json`.

| Methode | Pfad | Auth | Zweck |
| --- | --- | --- | --- |
| GET | `/` | – | Lebenszeichen, `{"message": "OK"}` |
| GET | `/ui` | – | Web-Oberfläche |
| GET | `/status` | API-Key | Laufzeit, RAM, CPU, Anzahl Loops |
| POST | `/monitor/start` | API-Key | Monitor anlegen, gibt `id` zurück |
| DELETE | `/monitor/stop/{id}` | API-Key | Monitor stoppen und löschen |
| POST | `/monitor/pause/{id}` | API-Key | Monitor anhalten |
| POST | `/monitor/resume/{id}` | API-Key | Monitor fortsetzen |
| GET | `/monitor/info/{id}` | API-Key | Daten eines Monitors |
| GET | `/monitor/info/all` | API-Key | Daten aller Monitore |
| GET | `/monitor/history/{id}` | API-Key | letzte 100 Ergebnisse |
| GET | `/monitor/log/{id}` | API-Key | Log-Datei des Monitors als Text |
| POST | `/agent/register` | API-Key | Agent registrieren, gibt `id` zurück |
| POST | `/agent/heartbeat` | Agent-Token | Heartbeat eines Agents |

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
| `interval_sec` | mindestens 5 |
| `timeout_ms` | mindestens 100; bei Heartbeat die Toleranz zusätzlich zum Intervall |
| `logging` | Ergebnisse zusätzlich in eine Log-Datei schreiben |

### Strategien

| Strategie | `strategy` im Request | Online, wenn |
| --- | --- | --- |
| ICMP | `{"icmp": {"ip": "192.168.1.10"}}` | mindestens 1 von 3 Pings beantwortet |
| TCP | `{"tcp": {"ip": "192.168.1.10", "port": 443}}` | Verbindung zum Port klappt |
| HTTP | `{"http": {"ip": "192.168.1.10", "path": "/", "port": 80, "https": false}}` | Statuscode 200–399 |
| Heartbeat | `{"heartbeat": {"mac": "aa:bb:cc:dd:ee:ff"}}` | letzter Heartbeat höchstens `interval_sec` + `timeout_ms` her |

Ein Heartbeat-Monitor setzt einen registrierten Agent mit dieser MAC voraus (sonst 404) und bekommt dieselbe `id` wie der Agent. Pro Agent ist nur ein Heartbeat-Monitor möglich (sonst 409).

### Statuscodes

| Code | Bedeutung |
| --- | --- |
| 400 | ungültige Werte, kein JSON oder ID ist keine UUID |
| 401 | API-Key oder Agent-Token fehlt oder ist falsch |
| 403 | MAC im Heartbeat passt nicht zum Agent |
| 404 | Monitor, Agent oder Log-Datei nicht gefunden |
| 409 | schon pausiert / nicht pausiert, Hostname oder MAC schon registriert, Heartbeat-Monitor existiert schon |
| 415 | `Content-Type` fehlt |
| 422 | Feld fehlt oder hat den falschen Typ |

Fehlerantworten haben einen leeren Body.

## Agents und Heartbeat

Ein Agent läuft auf dem überwachten Rechner und meldet sich regelmäßig beim Server. Erkannt wird er über seine MAC-Adresse. Der Server normalisiert MACs: `AA:BB:CC:DD:EE:FF`, `aa-bb-cc-dd-ee-ff` und `aabb.ccdd.eeff` gelten als dieselbe Adresse.

**Ablauf:**

1. **Registrieren:** `POST /agent/register` mit API-Key
   ```json
   { "hostname": "LNZPC042", "token": "<selbst erzeugtes Token>", "mac": "aa:bb:cc:dd:ee:ff" }
   ```
   Antwort: `{"message": "agent registered successfully", "id": "…"}`. Hostname und MAC müssen eindeutig sein.
2. **Heartbeat-Monitor starten:** `POST /monitor/start` mit API-Key und `{"heartbeat": {"mac": "…"}}` als Strategie. Erst danach werden Heartbeats angenommen.
3. **Heartbeats senden:** alle `interval_sec` Sekunden `POST /agent/heartbeat` mit Header `x-agent-token: <Token>`
   ```json
   { "id": "<id aus Schritt 1>", "mac": "aa:bb:cc:dd:ee:ff", "uptime": 86400, "agent_version": "0.1.0" }
   ```

Antwortet der Heartbeat mit **404**, ist entweder kein Monitor gestartet oder der Agent unbekannt (nach einem Server-Neustart). Der Agent kann das klären, indem er Schritt 2 wiederholt: Kommt dort ebenfalls 404, muss er sich neu registrieren.

### Beispiel-Agent

`service_agent.py` ist ein einfacher Agent ohne externe Abhängigkeiten. Er registriert sich beim ersten Start, startet seinen Heartbeat-Monitor, speichert `id` und Token in `service_agent_config.json` und schickt danach regelmäßig Heartbeats.

1. In `service_agent.py` `HOST`, `PORT` und `API_KEY` an deinen Server anpassen.
2. Starten:
   ```bash
   python service_agent.py
   ```

Nach einem Neustart des Servers ist die Registrierung weg. Dann `service_agent_config.json` löschen und den Agent neu starten.

## Einschränkungen

- **Kein Speicher auf Platte:** Monitore, Verlauf und Agents liegen nur im Arbeitsspeicher und sind nach einem Neustart weg. Die Log-Dateien bleiben erhalten.
- **Agents können nicht gelöscht werden.** Hostname und MAC bleiben bis zum Neustart des Servers belegt, auch wenn der Monitor gestoppt wurde.
- **Nur HTTP, kein TLS.** API-Key und Agent-Token gehen im Klartext übers Netz. Außerhalb eines vertrauenswürdigen Netzes nur hinter einem Reverse Proxy mit HTTPS betreiben.
- **Nur IPv4**, sowohl für Ziele als auch für Clients.
- **HTTPS-Checks gegen eine IP** schlagen an der Zertifikatsprüfung fehl, weil Zertifikate auf Hostnamen ausgestellt sind.
- **Der Beispiel-Agent enthält den Admin-API-Key.** Wer die Datei lesen kann, kann alle Monitore steuern. Für den echten Einsatz sollte die Registrierung ein Admin übernehmen und der Agent nur `id` und Token bekommen.
