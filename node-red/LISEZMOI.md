# 📊 Configuration Node-RED

[← Accueil](../README.md)

![Node-RED](https://img.shields.io/badge/Node--RED-Dashboard-8F0000?logo=nodered&logoColor=white)
![MQTT](https://img.shields.io/badge/MQTT-broker.emqx.io-660066?logo=mqtt&logoColor=white)
![InfluxDB](https://img.shields.io/badge/InfluxDB-1.x-22ADF6?logo=influxdb&logoColor=white)

## 🗺️ Vue d'ensemble

```mermaid
flowchart LR
    subgraph UP["📤 Uplink : capteurs"]
        A[mqtt in] --> B[change]
        B --> C[gauge]
        B --> D[chart]
        B --> E[(influxdb out)]
    end
    subgraph DOWN["📥 Downlink : pompe"]
        F[switch] --> G[mqtt out]
    end
```

---

## 1. 🧩 Modules à installer

**Menu → Manage palette → Install**

| Module | Rôle |
|---|---|
| `@flowfuse/node-red-dashboard` | Jauges, courbes et bouton |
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

### 🔹 `gauge` et `chart`

**Group :** `Smart Irrigation - LLOPi4S7`

| Capteur | Label | Min | Max | Unité |
|---|---|:---:|:---:|:---:|
| `temp` | Température | -10 | 50 | °C |
| `hum` | Humidité | 0 | 100 | % |
| `soil` | Sol | 0 | 100 | % |

Le `chart` se branche sur la même sortie que la `gauge` pour afficher la courbe.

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
| Données | `mqtt in` ➜ `change` ➜ `gauge` + `chart` + `influxdb out` |
| Commande | `switch` ➜ `mqtt out` |

## 6. 🚀 Déploiement

1. Cliquer sur **Deploy**.
2. Ouvrir le dashboard : <http://localhost:1880/dashboard>

> [!TIP]
> Le flux peut aussi être importé directement : **Menu → Import**, choisir `flows.json`, puis **Deploy**.
