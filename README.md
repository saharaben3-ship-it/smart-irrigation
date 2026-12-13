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
| 👩‍🎓 **Réalisé par** | Sarra Benmansour |
| 🌾 **Formation** | 4ᵉ année ingénieur d'État en agronomie (production végétale) |
| 🏛️ **Université** | Abou Bekr Belkaid, Tlemcen |
| 👩‍🏫 **Enseignante** | [nom de l'enseignante] |
| 🎯 **Promotion** | [promo] |
| 📅 **Année universitaire** | 2026-2027 |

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

## 📥 Télécharger en PDF

[![Tutoriel PDF]([https://img.shields.io/badge/📘_Tutoriel-Ouvrir_le_PDF-2F6B4F?style=for-the-badge](https://drive.google.com/file/d/14qNILOPR43v0NHXNJYIkQqBjKIhxE_gW/view?usp=drive_link))](Tutoriel_irrigation_ESP32.pdf)

## 📚 Contenu

| Page | Description |
|---|---|
| 📘 [Tutoriel](TUTORIEL.md) | Réaliser le projet de A à Z |
| 📝 [Rapport](RAPPORT.md) | Démarche, photos et vidéo |
| 💻 [Code ESP32](firmware/irrigation_mqtt) | Programme Arduino |
| 🔀 [Node-RED](node-red) | Flux et dashboard |
| 📡 [MQTTX](mqttx) | Tests des messages |
| 🗄️ [InfluxDB](influxdb) | Historique des mesures |

> [!NOTE]
> Le capteur de sol utilisé est défectueux : le toucher simule le déclenchement.

## 📄 Licence

MIT (voir le fichier [`LICENSE`](LICENSE)).
