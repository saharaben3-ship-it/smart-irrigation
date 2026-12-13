# 🌱 Système d'irrigation intelligent (IoT)

**Mini-projet du module Logiciels Libres et Open Source**

![ESP32-S3](https://img.shields.io/badge/ESP32--S3-N16R8-E7352C?logo=espressif&logoColor=white)
![MQTT](https://img.shields.io/badge/MQTT-EMQX-660066?logo=mqtt&logoColor=white)
![Node-RED](https://img.shields.io/badge/Node--RED-Dashboard-8F0000?logo=nodered&logoColor=white)
![InfluxDB](https://img.shields.io/badge/InfluxDB-1.8-22ADF6?logo=influxdb&logoColor=white)
![Licence](https://img.shields.io/badge/Licence-MIT-green)

| 👩‍🎓 Réalisé par | **Sarra Benmansour** |
|---|---|
| 🎓 Formation | 4ᵉ année ingénieur d'État en agronomie, production végétale |
| 🏛️ Université | Abou Bekr Belkaid, Tlemcen |
| 👨‍🏫 Enseignant | Pr Kazi Tani |
| 📅 Année universitaire | 2026-2027 |

---

## 🎯 Présentation

Une **ESP32-S3** mesure la température et l'humidité, communique en **MQTT** avec **Node-RED**, enregistre les données dans **InfluxDB** et pilote une pompe à distance.

**Intérêt agronomique :** suivre les conditions de la culture et préparer un arrosage déclenché selon le besoin, pour mieux gérer l'eau.

```mermaid
flowchart LR
    S[🌡️ Capteurs] --> E[ESP32-S3]
    E <--> M((MQTT))
    M <--> N[Node-RED]
    N --> D[📊 Dashboard]
    N --> I[(InfluxDB)]
    E --> R[Relais] --> P[🚰 Pompe]
```

## 📂 Contenu

| Document | Description |
|---|---|
| 📘 [Tutoriel](TUTORIEL.md) | Réalisation de A à Z |
| 📄 Tutoriel PDF | ⏳ Bientôt disponible |
| 📝 [Rapport](RAPPORT.md) | Démarche, photos et vidéo |
| 💻 [Code ESP32](firmware/irrigation_mqtt) | Programme de la carte |
| 🔀 [Node-RED](node-red) | Configuration et flux |

> [!NOTE]
> Le capteur de sol utilisé est défectueux : le toucher simule le déclenchement. Les valeurs affichées ne sont donc pas des mesures réelles d'humidité du sol.

## 📜 Licence

Projet publié sous licence MIT (voir le fichier [`LICENSE`](LICENSE)).
