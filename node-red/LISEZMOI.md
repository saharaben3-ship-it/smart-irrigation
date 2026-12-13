# 📊 Configuration Node-RED

[← Accueil](../README.md)

![Node-RED](https://img.shields.io/badge/Node--RED-Dashboard-8F0000?logo=nodered&logoColor=white)
![MQTT](https://img.shields.io/badge/MQTT-broker.emqx.io-660066?logo=mqtt&logoColor=white)
![InfluxDB](https://img.shields.io/badge/InfluxDB-1.x-22ADF6?logo=influxdb&logoColor=white)

## 🗺️ Vue d'ensemble

```mermaid
flowchart LR
    T1[mqtt in temp] --> T2[change] --> T3[gauge]
    T2 --> T4[chart]
    T2 --> T5[(influxdb out)]
    H1[mqtt in hum] --> H2[change] --> H3[gauge]
    H2 --> H5[(influxdb out)]
    S1[mqtt in soil] --> S2[change] --> S3[gauge]
    S2 --> S5[(influxdb out)]
    P1[switch Water pump] --> P2[mqtt out cmd]
```

---

## 1. 🧩 Modules à installer

**Menu → Manage palette → Install**

| Module | Rôle |
|---|---|
| `@flowfuse/node-red-dashboard` | Jauges, courbe et bouton |
| `node-red-contrib-influxdb` | Sauvegarde des données |

## 2. 📡 Connexion MQTT

**Serveur :** `broker.emqx.io`  **Port :** `1883`

| Topic | Donnée | Sens |
|---|---|---|
| `LogicelsLibres/Sarra/temp` | 🌡️ Température | ESP32 → Node-RED |
| `LogicelsLibres/Sarra/hum` | 💧 Humidité de l'air | ESP32 → Node-RED |
| `LogicelsLibres/Sarra/soil` | 🌱 Humidité du sol | ESP32 → Node-RED |
| `LogicelsLibres/Sarra/cmd` | 🚰 Commande de la pompe | Node-RED → ESP32 |

> [!WARNING]
> `broker.emqx.io` est un broker public, utilisé ici pour la démonstration. Toute personne connaissant le topic peut envoyer une commande.

---

## 3. 📤 Flux Uplink : capteurs → dashboard et base de données

Répéter cette structure pour les 3 capteurs : `temp`, `hum` et `soil`.

### 🔹 `mqtt in`
S'abonner au topic correspondant.

### 🔹 `change`
Convertit le texte reçu en nombre. Régler `Set msg.payload` sur le type **expression (JSONata)** :

```text
$number(payload)
```

### 🔹 `gauge` (3 capteurs) et `chart` (température)

**Group :** `Smart Irrigation - LLOPi4S7`

| Capteur | Label | Min | Max | Unité |
|---|---|:---:|:---:|:---:|
| `temp` | Température | -10 | 50 | °C |
| `hum` | Humidité | 0 | 100 | % |
| `soil` | Sol | 0 | 100 | % |

Un seul `chart`, **Temperature (°C)**, est branché sur la sortie du `change` de la température.

### 🔹 `influxdb out`

| Paramètre | Valeur |
|---|---|
| Version | `1.x` |
| Hôte et port | `localhost:8086` |
| Database | `irrigation` |
| Measurement | `temp`, `hum` ou `soil` |

> [!IMPORTANT]
> Créer la base `irrigation` avant de déployer. Les majuscules et minuscules comptent.

---

## 4. 📥 Flux Downlink : contrôle de la pompe

| Nœud | Réglage |
|---|---|
| `switch` (Dashboard) | Label : `Water pump` |
| `mqtt out` | Topic : `LogicelsLibres/Sarra/cmd` |

Relier directement le `switch` au `mqtt out`.

## 5. 🔗 Ordre de câblage

| Flux | Chaîne |
|---|---|
| Température | `mqtt in` ➜ `change` ➜ `gauge` + `chart` + `influxdb out` |
| Humidité et sol | `mqtt in` ➜ `change` ➜ `gauge` + `influxdb out` |
| Commande | `switch` ➜ `mqtt out` |

## 6. 🚀 Déploiement

1. Cliquer sur **Deploy**.
2. Ouvrir le dashboard : <http://localhost:1880/dashboard>

> [!TIP]
> Le flux peut aussi être importé directement : **Menu → Import**, choisir `flows.json`, puis **Deploy**.
