# Rapport de projet : système d’irrigation intelligent

[← Accueil](README.md)

**Module :** Logiciels Libres et Open Source
**Réalisé par :** Sarra BENMANSOUR
**Promotion :** 4ème ingénieur en agronomie - Production Végétale
**Année :** 2026/2027

## 1. Objectif
Lire des données environnementales, les transmettre par MQTT, les afficher, les enregistrer et commander une pompe à distance, en s’appuyant sur des logiciels libres.

## 2. Architecture
Capteurs → ESP32-S3 → MQTT → Node-RED → dashboard et InfluxDB. La commande fait le chemin inverse.

## 3. Outils et licences

| Outil | Rôle | Licence |
|---|---|---|
| Arduino IDE 2 | Programmation | AGPL-3.0 |
| Cœur Arduino ESP32 | Support de la carte | LGPL-2.1 |
| PubSubClient | Client MQTT | MIT |
| Adafruit AHTX0 | Lecture du capteur | voir son dépôt |
| Node-RED | Flux et dashboard | Apache-2.0 |
| InfluxDB 1.8 OSS | Base de données | MIT |
| MQTTX | Tests MQTT | Apache-2.0 |

Le broker `broker.emqx.io` est un service public gratuit utilisé pour la démonstration.

## 4. Réalisation

### Montage
![Montage](images/montage.jfif)

### Flux Node-RED
![Flux](images/flux.png)

### Dashboard
![Dashboard](images/dashboard.png)

### Historique InfluxDB
![InfluxDB](images/influxdb.png)

### Programmation avec Arduino IDE
![Arduino](images/arduino.png)

### Test de la communication avec MQTTX
![MQTTX](images/mqttx.png)

## 5. Vidéo de démonstration
[[Coller ici le lien de la vidéo, seul sur sa ligne]](https://drive.google.com/drive/folders/14l44RTfhaB1yrzjFgI2NsFp8_qzDzUmR?usp=sharing)

## 6. Difficultés et solutions

| Difficulté | Solution |
|---|---|
| Capteur de sol défectueux | Le toucher simule le déclenchement |
| La pompe perturbe la mesure | Capteur ignoré pendant l’arrosage, repos de 10 s |
| Bouton sans effet | Le code accepte aussi true/false |
| Base introuvable | Respect exact du nom (majuscules) |

## 7. Limites et améliorations
La valeur du sol (0 ou 100) n’est pas une mesure réelle. Le broker public n’est pas protégé. Améliorations : capteur neuf et calibré, broker privé, mode automatique, historique de la pompe.

## 8. Conclusion
Ce projet cumule plusieurs aspects techniques: programation, assemblages, architecture des flux, orientation solution, dashboards, base de données, MQTT et autres.
