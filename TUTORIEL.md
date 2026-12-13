# Tutoriel : irrigation intelligente avec ESP32-S3, de A à Z

[← Accueil](README.md)

À la fin, un dashboard affiche la température et l’humidité, enregistre les mesures et autorise une pompe déclenchée par le capteur de sol.

## 1. Matériel
- ESP32-S3 (N16R8) et câble USB de données
- Capteur AHT20 ou AHT30 (I2C)
- Capteur capacitif d’humidité du sol
- Module relais 1 canal 5 V
- Mini pompe 3-5 V, adaptateur 5 V 2 A, prise DC femelle à bornier
- Breadboard et câbles
- 13 jumpers mâle-mâle
- 2 jumpers mâle-femelle

## 2. Logiciels
1. **Arduino IDE 2**, puis dans le Boards Manager : « esp32 » d’Espressif Systems.
2. Dans le Library Manager : **PubSubClient** (Nick O’Leary) et **Adafruit AHTX0** (accepter les dépendances).
3. **Node.js** (version LTS), puis dans un terminal : `npm install -g --unsafe-perm node-red`
4. **InfluxDB 1.8.10** : [zip Windows](https://dl.influxdata.com/influxdb/releases/influxdb-1.8.10_windows_amd64.zip), à extraire dans `C:\influxdb`.
5. **MQTTX**, pour les tests.

## 3. Câblage
⚠️ Débrancher l’USB et l’adaptateur avant de câbler.

| Module | Broche | Vers |
|---|---|---|
| AHT20/30 | VCC, GND | 3V3, GND |
| AHT20/30 | SDA, SCL | GPIO11, GPIO12 |
| Capteur de sol | VCC, GND, AOUT | 3V3, GND, GPIO6 |
| Relais | VCC, GND, IN | 5V, GND, GPIO7 |

Circuit de la pompe, séparé de la carte :

- adaptateur (+) → COM
- NO → pompe (+)
- pompe (−) → adaptateur (−)

La diode se place aux bornes de la pompe, bague côté (+). Vérifier au multimètre que la broche 5V de la carte délivre bien 5 V. La pompe ne doit jamais tourner à sec.

## 4. Téléverser le code
1. Ouvrir `firmware/irrigation_mqtt/irrigation_mqtt.ino`.
2. Copier `secrets.example.h` en `secrets.h` et saisir le Wi-Fi (réseau 2,4 GHz).
3. Choisir la carte **ESP32S3 Dev Module** et le port, puis **Upload**.
4. Ouvrir le moniteur série à **115200**. S’il reste vide, activer « USB CDC On Boot » et téléverser à nouveau.
5. Attendre « MQTT connecte ».

Pour réutiliser ce projet, remplacer `LogicelsLibres/Sarra` par ses propres topics, dans le code et dans Node-RED.

## 5. Base de données
1. Lancer `influxd.exe` et laisser la fenêtre ouverte.
2. Lancer `influx.exe` et taper : `CREATE DATABASE irrigation`
3. Vérifier avec `SHOW DATABASES`. Les majuscules comptent.

## 6. Node-RED
1. Taper `node-red` dans un terminal, ouvrir `http://localhost:1880`.
2. Menu → Manage palette → Install : `@flowfuse/node-red-dashboard` et `node-red-contrib-influxdb`.
3. Menu → Import : choisir `node-red/flows.json`, puis **Deploy**.

Pour construire le flux soi-même :

- Pour `temp`, `hum` et `soil` : un nœud **mqtt in** (`broker.emqx.io:1883`), puis un nœud **change** qui règle `msg.payload` sur l’expression `$number(payload)`.
- Relier chaque nœud change à une **gauge**, à un **chart** (ligne) et à un **influxdb out**.
- Serveur InfluxDB : version 1.x, `localhost:8086`, base `irrigation`. Mesures : `temp`, `hum`, `soil`.
- Un **switch** relié à un **mqtt out** sur `LogicelsLibres/Sarra/cmd`.

## 7. Tester
1. Ouvrir `http://localhost:1880/dashboard`.
2. Sans l’adaptateur, activer le bouton et toucher le capteur : le relais doit faire « clic ».
3. Plonger la pompe dans l’eau, brancher l’adaptateur et recommencer.
4. Vérifier l’historique : `USE irrigation` puis `SELECT * FROM temp ORDER BY time DESC LIMIT 5`

La pompe tourne 10 s, se repose 10 s, puis le capteur est relu.

**Calibration :** relever `raw` au repos et au toucher (ou dans la terre sèche et humide), puis placer `SEUIL` entre les deux. Avec un capteur capacitif en bon état, la valeur baisse quand le sol est humide : la condition devient `raw > SEUIL` pour un sol **sec**.

## 8. Dépannage

| Problème | Solution |
|---|---|
| `manuel` reste à 0 | Vérifier le topic et Deploy ; le code accepte on/off et true/false |
| `Node Red perd acces au serveur` | vérifier si console InfluxDB en core ouverte |
| `Capteur de sol défaillant (valeurs oscillantes et incohérentes)` | Contournement logiciel : le capteur est utilisé comme un déclencheur tactile (valeur > seuil = sol humide à 100%, sinon 0%). |
| `montage de pompe correcte mais pompe ne lance pas` | in out sur epsp32s3 soudés |
| La valeur monte quand la pompe tourne | Éloigner les fils, ajouter la diode ; le code ignore le capteur pendant l’arrosage |
