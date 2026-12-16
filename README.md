# 🌱 Système d'irrigation intelligent (IoT)

![ESP32-S3](https://img.shields.io/badge/ESP32--S3-Arduino-00979D?logo=arduino&logoColor=white)
![MQTT](https://img.shields.io/badge/MQTT-broker.emqx.io-660066?logo=mqtt&logoColor=white)
![Node-RED](https://img.shields.io/badge/Node--RED-Dashboard-8F0000?logo=nodered&logoColor=white)
![InfluxDB](https://img.shields.io/badge/InfluxDB-1.8-22ADF6?logo=influxdb&logoColor=white)
![Licence](https://img.shields.io/badge/Licence-MIT-green)

> Une **ESP32-S3** mesure l'environnement, communique en **MQTT** avec **Node-RED**, enregistre les données dans **InfluxDB** et pilote une **pompe**.

## 🎓 Fiche du projet

| | |
|---|---|
| 📖 **Module** | Logiciels Libres et Open Source |
| 👩‍🏫 **Responsable** | Dr. Kazi Tani |
| 👩‍🎓 **Réalisé par** | Sarra Benmansour |
| 🌾 **Formation** | 4ᵉ année ingénieur d'État en agronomie (production végétale) |
| 🏛️ **Université** | Abou Bekr Belkaid, Tlemcen |
| 📅 **Année universitaire** | 2026-2027 |

## 📝 Résumé

Ce projet consiste en la conception d'un système d'irrigation automatisé basé sur un microcontrôleur ESP32-S3. L'architecture repose sur la lecture de capteurs (température/humidité via I2C et humidité du sol via ADC) et sur la communication bidirectionnelle via le protocole MQTT (broker EMQX). Les données sont supervisées et contrôlées sur un dashboard Node-RED, avec un archivage historique assuré par InfluxDB. Le contrôle de la pompe s'effectue via un relais, avec une logique cyclique (10s d'activation / 10s de repos) et un mode manuel distant. Face à la défaillance matérielle du capteur de sol (valeurs instables), une méthode de contournement logicielle a été implémentée : le capteur est utilisé comme un déclencheur tactile basé sur un seuil ADC, garantissant la validation fonctionnelle de la chaîne complète (acquisition, transmission, stockage et actionnement).

## 🗺️ Architecture

```mermaid
flowchart LR
    S[Capteurs] --> E[ESP32-S3]
    E <-->|MQTT| B((Broker))
    B <--> N[Node-RED]
    N --> D[Dashboard]
    N --> I[(InfluxDB)]
    E --> R[Relais] --> P[Pompe]
```

## 📚 Contenu

| Page | Description |
|---|---|
| 📘 [Tutoriel](TUTORIEL.md) | Réaliser le projet de A à Z |
| 📝 [Rapport](RAPPORT.md) | Démarche, photos et vidéo |
| 💻 [Code ESP32](firmware/irrigation_mqtt) | Programme Arduino |
| 🔀 [Node-RED](node-red) | Flux et dashboard |
| 📡 [MQTTX](firmware/irrigation_mqtt/README_MQTTX.md) | Tests des messages |
| 🗄️ [InfluxDB](InfluxDB/README.md) | Historique des mesures |

### 📥 Télécharger le Tutoriel en PDF
👉 **[Cliquez ici pour télécharger le PDF](https://drive.google.com/uc?export=download&id=14qNILOPR43v0NHXNYlkQqBjKJhxE_gW)**

> [!NOTE]
> Le capteur de sol utilisé est défectueux : le toucher simule le déclenchement.

## 📄 Licence

MIT (voir le fichier [`LICENSE`](LICENSE)).
