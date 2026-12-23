# AnyMonitor

Technische-Doku in /docs

Monitoring-API in Rust: prüft Hosts in festen Intervallen per **ICMP**, **TCP** oder **HTTP** und nimmt **Heartbeats** von Agents entgegen. Ergebnisse, Verlauf und Logs sind über eine REST-API und eine eingebaute Web-Oberfläche abrufbar.

Gebaut mit [Axum](https://github.com/tokio-rs/axum), [Tokio](https://tokio.rs) und [sqlx](https://github.com/launchbadge/sqlx). Jeder Monitor läuft als eigener Tokio-Task. Clients, Agents, Monitore und ihre Verläufe werden in einer SQLite-Datei gespeichert und überleben einen Neustart.

## Funktionen

- **Strategien:** ICMP (Ping), TCP (Port offen?), HTTP (Statuscode), Heartbeat (Agent meldet sich)
- **Monitore steuern:** starten, pausieren, fortsetzen, stoppen
- **Persistenz:** Clients, Agents, Monitore und die letzten 100 Ergebnisse pro Monitor in SQLite; nach einem Neustart laufen alle nicht pausierten Monitore mit vollem Verlauf weiter
- **Authentifizierung:**
    - API-Key nur zum Registrieren von Clients und für Admin-Zugriff auf Clients
    - Clients (z. B. die Web-UI) signieren jeden Request mit HMAC-SHA256
    - Agents signieren ihre Heartbeats mit einem eigenen, vom Server abgeleiteten Schlüssel
    - Zeitstempel im Request, ±60 s Toleranz; Vergleiche in konstanter Zeit
- **Clients verwalten:** registrieren, Infos abrufen, Name/Plattform/Version ändern, löschen
- **Agents:** Registrierung über MAC-Adresse, Umbenennen, Heartbeat mit Systeminfos (Uptime, angemeldeter Benutzer, ausstehender Neustart, …)
- **Eingabeprüfung:** Grenzen für Intervall, Timeout, MAC, Hostname, HTTP-Pfad und Client-Felder
- **Fehlerantworten mit Text:** jede Fehlerantwort hat einen JSON-Body `{"error": "…"}`
- **Logging:** Runtime-Log, Access-Log (jeder Request mit Status und Dauer), DB-Log, optional ein Log pro Monitor
- **Status:** Laufzeit, RAM, CPU, Anzahl laufender Loops, registrierter Clients, Agents und Monitore
- **Web-UI** unter `/ui`: Monitorliste mit Verlauf, Diagramm und Log, Agents, Client-Verwaltung und eine umfangreiche Test-Suite für die API (über 170 Szenarien)
- **Graceful Shutdown:** Strg+C bzw. SIGTERM beendet alle Loops und wartet bis zu 5 s pro Loop

## Projektstruktur

```
AnyMonitor/
├── api/                        # Server (Binary)
│   └── src/
│       ├── main.rs             # Start, Laden aus der DB, Shutdown
│       ├── router.rs           # Routen, Handler, Auth-Prüfung, Access-Log-Middleware
│       ├── app_state.rs        # gemeinsamer Zustand, Monitore, Agents und Clients verwalten
│       ├── monitor.rs          # Strategien, MonitorEntry, MonitorInfo
│       ├── loops.rs            # ein Loop pro Strategie
│       ├── checks.rs           # ICMP-, TCP-, HTTP- und Heartbeat-Checks
│       ├── check_results.rs    # Ergebnis-Typen und Trait zum Persistieren
│       ├── agent.rs            # Agent, Schlüsselableitung und Signaturprüfung
│       ├── client.rs           # Client, Schlüsselableitung und Signaturprüfung
│       ├── requests.rs         # Request-Bodies und ihre Grenzen
│       ├── responses.rs        # Antwort-Typen (Status)
│       ├── errors.rs           # Fehler-Enum → Statuscode + JSON-Body, Log-Trait
│       ├── db.rs               # SQLite-Zugriff
│       └── static/index.html   # Web-UI (wird beim Kompilieren eingebettet)
├── helpers/                    # Bibliothek: Config und Logger
├── Client/                     # Platzhalter für einen späteren Admin-Client
└── client_agents/
    ├── v1/                     # Python-Agent (noch auf dem alten Auth-Stand, siehe unten)
    ├── host_data/              # C-Tool zum Auslesen von Hardware-Daten (SMBIOS) als JSON
    └── minimum/                # alte Einzeldatei-Agents (nicht mehr kompatibel)
```

## Voraussetzungen

- Rust (stable) mit Cargo
- Für **ICMP**: Rechte für Raw Sockets
    - Windows: Server als Administrator starten
    - Linux: als root oder mit `sudo setcap cap_net_raw+ep target/release/api`

## Starten

```bash
cargo run -p api
```

Beim ersten Start legt der Server eine `config.json` an (siehe unten). Danach erreichst du:

- die API unter `http://127.0.0.1:8000`
- die Web-UI unter `http://127.0.0.1:8000/ui`

**Erster Start der Web-UI:** Die UI hat noch keine Zugangsdaten. Im Client-Panel den API-Key eintragen und einen Namen und eine Plattform vergeben, dann registriert sich die UI über `POST /client/register` als Client. ID und Token speichert sie im `localStorage` des Browsers und signiert damit alle weiteren Requests.

## Konfiguration

Die Config liegt hier und wird beim ersten Start mit Standardwerten erzeugt:

| System | Pfad |
| --- | --- |
| Windows | `%PROGRAMDATA%\AnyMonitor\config.json` |
| Linux | `/etc/anymonitor/config.json` |

| Feld | Standard | Bedeutung |
| --- | --- | --- |
| `runtime_log_file` | `runtime.log` neben der Config | Log des Servers (Start, Fehler, abgelehnte Requests, Shutdown) |
| `monitor_log_dir` | `monitors/` neben der Config | Ordner für die Log-Dateien der einzelnen Monitore |
| `access_log_file` | `access.log` neben der Config | eine Zeile pro Request: Methode, Pfad, Status, IP, Dauer |
| `db_log_file` | `db.log` neben der Config | Log für Datenbankfehler |
| `db_file` | `anymonitor.db` im Arbeitsverzeichnis | SQLite-Datei mit Clients, Agents, Monitoren und ihren Verläufen |
| `address` | `127.0.0.1` | IPv4-Adresse, auf der der Server lauscht; `0.0.0.0` für alle Netzwerkkarten |
| `port` | `8000` | Port des Servers |
| `api_key` | SHA-256 von `abc` | **Hash** des API-Keys als Array aus 32 Bytes |
| `token_key_clients` | zufällig | Geheimer Schlüssel, aus dem die Client-Tokens abgeleitet werden (32 Bytes) |
| `token_key_agents` | zufällig | Geheimer Schlüssel, aus dem die Agent-Tokens abgeleitet werden (32 Bytes) |

Alle Felder sind Pflicht. Fehlt ein Feld (z. B. in einer Config aus einer älteren Version), startet der Server nicht: Feld ergänzen oder die Datei löschen, sie wird neu angelegt.

### API-Key ändern

In der Config steht nicht der Key selbst, sondern sein SHA-256-Hash als Zahlen-Array. Der Standard-Key ist `abc` und sollte vor dem ersten echten Einsatz ersetzt werden. Den Hash für einen neuen Key erzeugt z. B.:

```bash
python -c "import hashlib, json; print(json.dumps(list(hashlib.sha256(b'MEIN-LANGER-ZUFAELLIGER-KEY').digest())))"
```

Das Ergebnis als Wert von `api_key` eintragen und den Server neu starten. In der Web-UI und bei `curl` wird weiterhin der Key im Klartext gesendet.

### Wichtig: Token-Keys nicht verlieren

`token_key_clients` und `token_key_agents` werden nur beim Anlegen der Config erzeugt. **Wer die Config löscht, bekommt neue Token-Keys.** Danach passen die Tokens aller registrierten Clients und Agents nicht mehr, und jeder signierte Request endet mit 401. Weil die Clients und Agents noch in der Datenbank stehen, schlägt eine Neuregistrierung von derselben IP bzw. MAC mit 409 fehl. Abhilfe: alten Client per API-Key löschen (`DELETE /client/delete/{id}` mit `x-api-key`) bzw. die Datenbank löschen, dann neu registrieren.

Die Config enthält damit Geheimnisse und sollte nur für den Benutzer lesbar sein, unter dem der Server läuft.

### Weitere Hinweise

- Der Standardwert für `db_file` ist das **Arbeitsverzeichnis** beim ersten Start. Als Windows-Dienst ist das `C:\Windows\System32`. Wer einen festen Ort will, trägt ihn in der Config ein.
- Neben der `.db` legt SQLite `-wal`- und `-shm`-Dateien an. Zum Sichern alle drei zusammen kopieren oder den Server vorher beenden.

## Authentifizierung

Es gibt drei Arten, sich beim Server auszuweisen:

| Art | Header | Wofür |
| --- | --- | --- |
| API-Key | `x-api-key` | Clients registrieren; Admin-Zugriff auf beliebige Clients (Info, Update, Löschen) |
| Client-Signatur | `x-client-id`, `x-timestamp`, `x-hmac` | alle Monitor- und Agent-Verwaltungs-Endpoints, `/status`, eigener Client |
| Agent-Signatur | `x-timestamp`, `x-hmac` (ID steht im Body) | `POST /agent/heartbeat` |

### Client-Signatur

Bei der Registrierung bekommt ein Client seine `id` und einen `client_token` (64 Hex-Zeichen). Der Token ist der Schlüssel `K`:

```
K = HMAC-SHA256(token_key_clients, client_id als 16 Rohbytes)
```

Der Server speichert `K` nicht, sondern berechnet ihn bei jedem Request neu. Für jeden Request bildet der Client:

```
nachricht = name + "\n" + platform + "\n" + timestamp + "\n" + path + "\n" + method
x-hmac    = hex( HMAC-SHA256(K, nachricht) )
```

- `name` und `platform` sind die Werte, mit denen der Client gespeichert ist. Nach einem `POST /client/update` müssen die neuen Werte verwendet werden.
- `timestamp` ist die Unix-Zeit in Sekunden (als Text, gleich wie im Header `x-timestamp`) und darf höchstens 60 s von der Serverzeit abweichen.
- `path` ist der Pfad ohne Host und ohne Query-String, z. B. `/monitor/info/all`.
- `method` ist die HTTP-Methode in Großbuchstaben.
- Der **Body wird nicht signiert**.

Beispiel in Python:

```python
import hashlib, hmac, time, urllib.request

CLIENT_ID = "d29cdd29-4526-4610-b539-ee0c062758e2"
TOKEN     = bytes.fromhex("<client_token>")
NAME, PLATFORM = "webui", "browser"

def signed_request(method: str, path: str) -> urllib.request.Request:
    ts = str(int(time.time()))
    msg = "\n".join([NAME, PLATFORM, ts, path, method]).encode()
    sig = hmac.new(TOKEN, msg, hashlib.sha256).hexdigest()
    return urllib.request.Request(
        f"http://127.0.0.1:8000{path}", method=method,
        headers={"x-client-id": CLIENT_ID, "x-timestamp": ts, "x-hmac": sig},
    )

print(urllib.request.urlopen(signed_request("GET", "/status")).read().decode())
```

### Agent-Signatur

Bei der Registrierung eines Agents gibt der Server `id` und `agent_token` zurück:

```
K         = HMAC-SHA256(token_key_agents, agent_id als 16 Rohbytes)
nachricht = mac + "\n" + timestamp + "\n" + path + "\n" + method
x-hmac    = hex( HMAC-SHA256(K, nachricht) )
```

`mac` ist die normalisierte MAC (12 Hex-Zeichen, Kleinbuchstaben, ohne Trennzeichen), so wie der Server sie gespeichert hat.

### Client-Endpoints mit API-Key oder Signatur

`/client/info/{id}`, `/client/update` und `/client/delete/{id}` akzeptieren beides:

- **mit `x-api-key`:** nur der Key wird geprüft, Zugriff auf jeden Client (Admin)
- **mit Signatur:** ein Client darf nur sich selbst abfragen, ändern oder löschen, sonst 403

## API

Request-Bodies sind JSON mit `Content-Type: application/json`.

| Methode | Pfad | Auth | Zweck |
| --- | --- | --- | --- |
| GET | `/` | – | Lebenszeichen, `{"message": "OK"}` |
| GET | `/ui` | – | Web-Oberfläche |
| GET | `/status` | Client | Laufzeit, RAM, CPU, Anzahl Loops, Agents und Monitore |
| POST | `/client/register` | API-Key | Client registrieren, gibt `id` und `client_token` zurück |
| GET | `/client/info/{id}` | API-Key oder Client (nur sich selbst) | Daten eines Clients |
| POST | `/client/update` | API-Key oder Client (nur sich selbst) | Name, Plattform, Version ändern |
| DELETE | `/client/delete/{id}` | API-Key oder Client (nur sich selbst) | Client löschen |
| POST | `/monitor/start` | Client | Monitor anlegen, gibt `id` zurück |
| DELETE | `/monitor/stop/{id}` | Client | Monitor stoppen und löschen |
| POST | `/monitor/pause/{id}` | Client | Monitor anhalten |
| POST | `/monitor/resume/{id}` | Client | Monitor fortsetzen |
| GET | `/monitor/info/{id}` | Client | Daten eines Monitors |
| GET | `/monitor/info/all` | Client | Daten aller Monitore |
| GET | `/monitor/history/{id}` | Client | letzte 100 Ergebnisse |
| GET | `/monitor/log/{id}` | Client | Log-Datei des Monitors als Text |
| POST | `/agent/register` | Client | Agent registrieren, gibt `id` und `agent_token` zurück |
| POST | `/agent/update` | Client | Hostname eines Agents ändern |
| GET | `/agent/info/{id}` | Client | Daten eines Agents (ohne Token) |
| DELETE | `/agent/delete/{id}` | Client | Agent und seinen Heartbeat-Monitor löschen |
| POST | `/agent/heartbeat` | Agent | Heartbeat eines Agents |

### Clients

**Registrieren** (pro IP-Adresse nur ein Client, sonst 409):

```bash
curl -X POST http://127.0.0.1:8000/client/register \
  -H "Content-Type: application/json" \
  -H "x-api-key: <API-KEY>" \
  -d '{"name":"webui","version":"0.1","platform":"browser"}'
```

```json
{ "message": "successfully registered client", "id": "d29cdd29-…", "client_token": "9f3c…" }
```

Der `client_token` wird nur bei der Registrierung ausgegeben. Er lässt sich aus der Config neu berechnen, einen Endpoint dafür gibt es aber noch nicht.

**Ändern:** `POST /client/update` mit `{"id": "…", "name": "…", "version": "…", "platform": "…"}`. Die IP bleibt unverändert.

| Feld | Regel |
| --- | --- |
| `name` | 3 bis 50 Bytes |
| `platform` | 3 bis 12 Bytes |
| `version` | 3 bis 10 Bytes |

### Monitor starten

Das Ziel steckt in der Strategie, ein eigenes `target`-Feld gibt es nicht.

```json
{ "strategy": {"tcp": {"ip": "192.168.1.10", "port": 443}}, "interval_sec": 10, "timeout_ms": 2000, "logging": true }
```

Antwort:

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

| Strategie | `strategy` im Request | Ergebnis |
| --- | --- | --- |
| ICMP | `{"icmp": {"ip": "192.168.1.10"}}` | 3 Pings: gesendet, empfangen, Verlust in %, mittlere RTT |
| TCP | `{"tcp": {"ip": "192.168.1.10", "port": 443}}` | `open`, `closed`, `filtered`, `unreachable` oder Fehler, Verbindungszeit |
| HTTP | `{"http": {"ip": "192.168.1.10", "path": "/", "port": 80, "https": false}}` | Statuscode und Antwortzeit, oder `timeout` / `connect` / Fehlertext |
| Heartbeat | `{"heartbeat": {"mac": "aa:bb:cc:dd:ee:ff"}}` | `alive`, wenn der letzte Heartbeat höchstens `interval_sec` + `timeout_ms` her ist, plus die Daten des Heartbeats |

- **HTTP:** `path` muss mit `/` beginnen, darf nicht mit `//` beginnen, höchstens 255 Zeichen lang sein und nur druckbares ASCII enthalten. Query-Parameter sind erlaubt (`/health?full=1`). Redirects werden nicht verfolgt; ein 301 wird als 301 gemeldet. Jeder Statuscode wird gespeichert, auch 4xx und 5xx.
- **Heartbeat:** setzt einen registrierten Agent mit dieser MAC voraus (sonst 404) und bekommt dieselbe `id` wie der Agent. Pro Agent ist nur ein Heartbeat-Monitor möglich (sonst 409). Der erste Check läuft erst nach einem Intervall, damit der Agent Zeit für seinen ersten Heartbeat hat.

### Verlauf

Jeder Monitor hält die letzten 100 Ergebnisse — sowohl im Arbeitsspeicher als auch in SQLite. Nach einem Server-Neustart werden die Verläufe beim Laden der Monitore aus der DB wiederhergestellt. Beim Stoppen eines Monitors wird sein Verlauf aus der DB gelöscht.

### Fehlerantworten

Jede Fehlerantwort hat einen JSON-Body mit dem Grund:

```json
{ "error": "entry with id '3f2a9c1e-5b7d-4e8a-9c21-7d4e5f6a8b90' not found" }
```

Bei 500 steht dort nur `"internal server error"`; die Details stehen im Log. Ausnahme: Fehler, die Axum selbst erzeugt (ungültige UUID im Pfad, fehlender `Content-Type`, falsches JSON), kommen als Klartext.

| Code | Bedeutung |
| --- | --- |
| 400 | Wert außerhalb der Grenzen, ungültiger HTTP-Pfad, MAC nicht 12 Hex-Zeichen, IPv6-Aufrufer, ID ist keine UUID |
| 401 | API-Key fehlt oder ist falsch; Signatur fehlt, ist falsch oder der Zeitstempel ist älter als 60 s |
| 403 | ein signierter Client greift auf einen anderen Client zu |
| 404 | Monitor, Agent, Client oder Log-Datei nicht gefunden (auch bei unbekannter `x-client-id`) |
| 405 | falsche HTTP-Methode |
| 406 | Heartbeat abgelehnt: MAC passt nicht zum Monitor, oder Monitor ist pausiert |
| 409 | schon pausiert / nicht pausiert, MAC schon registriert, Heartbeat-Monitor existiert schon, Client für diese IP existiert schon |
| 415 | `Content-Type` fehlt |
| 422 | Feld fehlt oder hat den falschen Typ |
| 500 | Datenbank- oder interner Fehler |

Weil der JSON-Body vor der Signatur geprüft wird, gibt ein kaputter Body 400/422 zurück, auch wenn die Signatur ebenfalls falsch ist.

## Agents und Heartbeat

Ein Agent läuft auf dem überwachten Rechner und meldet sich regelmäßig beim Server. Erkannt wird er über seine MAC-Adresse. Der Server normalisiert MACs: `AA:BB:CC:DD:EE:FF`, `aa-bb-cc-dd-ee-ff` und `aabb.ccdd.eeff` gelten als dieselbe Adresse. Nach dem Normalisieren müssen genau 12 Hex-Zeichen übrig bleiben.

**Ablauf:**

1. **Registrieren:** `POST /agent/register` mit Client-Signatur (also z. B. über die Web-UI oder ein Admin-Tool, nicht durch den Agent selbst)
   ```json
   { "hostname": "LNZPC042", "mac": "aa:bb:cc:dd:ee:ff", "ip_address": "192.168.1.42" }
   ```
   Antwort: `{"message": "agent registered successfully", "id": "…", "agent_token": "…"}`. Die MAC muss eindeutig sein, der Hostname nicht (höchstens 50 Bytes). `ip_address` ist Pflicht, wird aber derzeit nicht gespeichert.
2. **Heartbeat-Monitor starten:** `POST /monitor/start` mit `{"heartbeat": {"mac": "…"}}` als Strategie. Erst danach werden Heartbeats angenommen.
3. **Agent einrichten:** `id`, `agent_token` und MAC dem Agent mitgeben.
4. **Heartbeats senden:** alle `interval_sec` Sekunden `POST /agent/heartbeat` mit `x-timestamp` und `x-hmac` (Agent-Signatur):
   ```json
   {
     "id": "<id aus Schritt 1>",
     "mac": "aa:bb:cc:dd:ee:ff",
     "uptime": 86400,
     "agent_version": "0.1.0",
     "last_update": "2026-12-20T03:00:00+01:00",
     "pending_reboot": false,
     "pending_update": false,
     "logged_in_user": "lbrandstaetter",
     "cpu_usage": 12.5,
     "ram_usage": 48.0,
     "volume_storage": {"C:": 61.2}
   }
   ```
   Alle Felder sind Pflicht. `agent_version` höchstens 10 Bytes, `logged_in_user` höchstens 100 Bytes (leer → `N/A`), `last_update` als RFC-3339-Zeitstempel mit Zeitzone. `cpu_usage`, `ram_usage`, `pending_update` und `volume_storage` werden angenommen, aber derzeit nicht gespeichert.

Agents und Monitore bleiben über einen Server-Neustart erhalten; der Agent muss sich danach nicht neu registrieren.

**Agent löschen:** `DELETE /agent/delete/{id}` mit Client-Signatur. Löscht den Agent und stoppt seinen Heartbeat-Monitor.

**Agent umbenennen:** `POST /agent/update` mit `{"id": "…", "hostname": "…"}` (3 bis 50 Bytes). MAC, ID und laufender Heartbeat-Monitor bleiben unverändert.

### Python-Agent (`client_agents/v1`)

Der Python-Agent ist **noch nicht an das aktuelle Auth-Schema angepasst**. Er registriert sich selbst mit `x-api-key` und einem selbst erzeugten Token und sendet Heartbeats mit `x-agent-token`. Der aktuelle Server lehnt das mit 422 ab, weil Pflichtfelder fehlen (`ip_address` bei der Registrierung, die neuen Heartbeat-Felder). Bis zur Anpassung dient er nur als Vorlage. Was er künftig brauchen wird: `id`, `agent_token` und MAC aus der Registrierung, die Agent-Signatur und den vollständigen Heartbeat-Body von oben.

Unter `client_agents/v1/python/build` liegen Build-Skripte für PyInstaller und Nuitka (Windows und Linux). Die alten Agents in `client_agents/minimum` sind ebenfalls nicht mehr kompatibel.

## Web-UI und Test-Suite

Die UI unter `/ui` zeigt eine Monitor-Liste mit Sparkline und Verfügbarkeits-Prozent, eine Detailansicht mit Latenz-Chart, Verlaufstabelle und Monitor-Log, eine Agent-Übersicht aus den Heartbeat-Monitoren sowie die Client-Verwaltung. Darunter steckt eine **Test-Suite** mit über 170 Szenarien, die den Server end-to-end gegen seine eigene API prüft: Signatur-Varianten, Validierung, Not-Found/Conflict-Pfade, Race Conditions beim parallelen Registrieren und Starten, erfolgreiche TCP/HTTP-Checks und Heartbeat-Fluss. Testmonitore und Test-Agents werden danach wieder entfernt.

## Einschränkungen

- **Config löschen macht alle Tokens ungültig**, siehe [Token-Keys nicht verlieren](#wichtig-token-keys-nicht-verlieren).
- **Tokens werden nur einmal ausgegeben.** Wer den `client_token` oder `agent_token` verliert, muss den Client bzw. Agent löschen und neu registrieren.
- **Ein Client pro IP-Adresse.** Mehrere Browser oder Tools auf demselben Rechner teilen sich einen Client.
- **Standard-API-Key `abc`:** Wird er nicht geändert, kann jeder im Netz Clients registrieren und damit alles steuern.
- **Pausieren eines Heartbeat-Monitors:** Der Server lehnt Heartbeats an einen pausierten Monitor mit 406 ab.
- **Nur HTTP, kein TLS.** Bei normalen Requests gehen nur Signaturen über die Leitung, aber der API-Key bei der Client-Registrierung und die Tokens in den Registrierungs-Antworten sind im Klartext lesbar. Außerdem ist der Body nicht signiert und kann unterwegs verändert werden. Ein abgefangener Request lässt sich innerhalb von 60 s wiederholen. Außerhalb eines vertrauenswürdigen Netzes nur hinter einem Reverse Proxy mit HTTPS betreiben.
- **Client-Registrierung über IPv6** endet mit 500 statt 400.
- **Keine Migrationen:** Eine Datenbank aus einer älteren Version behält ihr altes Schema. Abhilfe: DB-Datei löschen.
- **Nur IPv4**, sowohl für Ziele als auch für Clients.
- **HTTPS-Checks gegen eine IP** schlagen an der Zertifikatsprüfung fehl, weil Zertifikate auf Hostnamen ausgestellt sind.
- **Keine Einschränkung der Ziele:** Jeder registrierte Client kann den Server jedes Ziel prüfen lassen, auch im internen Netz.
- **Keine Rechte-Stufen:** Jeder registrierte Client darf alle Monitore und Agents sehen und steuern.
- **Keine Rate-Limits** und keine Obergrenze für die Anzahl der Monitore; Log-Dateien wachsen ohne Rotation.