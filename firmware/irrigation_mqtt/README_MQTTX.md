# 📡 Configuration MQTTX : test et supervision

[← Accueil](../README.md)

![MQTTX](https://img.shields.io/badge/MQTTX-Client_de_test-34C388)
![MQTT](https://img.shields.io/badge/MQTT-broker.emqx.io-660066?logo=mqtt&logoColor=white)

**MQTTX** sert à vérifier la transmission des données entre l'ESP32-S3 et le broker MQTT, et à tester la commande manuelle de la pompe.

```mermaid
flowchart LR
    ESP[ESP32-S3] -->|temp, hum, soil| B((broker.emqx.io))
    B --> M[MQTTX]
    M -->|cmd : on / off| B
    B --> ESP
```

---

## 1. 🔌 Créer la connexion

Cliquer sur **New Connection**, remplir, puis cliquer sur **Connect**.

| Champ | Valeur |
|---|---|
| Name | `Projet Irrigation` (au choix) |
| Host | `mqtt://` + `broker.emqx.io` |
| Port | `1883` |
| Username / Password | laisser vides (serveur public) |

## 2. 📥 S'abonner aux mesures

Ajouter ces 3 abonnements avec **+ New Subscription** :

| Topic | Donnée | Valeur |
|---|---|---|
| `LogicelsLibres/Sarra/temp` | 🌡️ Température | en °C |
| `LogicelsLibres/Sarra/hum` | 💧 Humidité de l'air | en % |
| `LogicelsLibres/Sarra/soil` | 🌱 État du sol | `0` ou `100` |

> [!TIP]
> Un seul abonnement à `LogicelsLibres/Sarra/#` reçoit tous les topics du projet, y compris les commandes.

## 3. 👀 Superviser en temps réel

Les valeurs s'affichent dans la zone des messages toutes les 5 secondes.

> [!NOTE]
> Le capteur de sol sert de déclencheur : si `raw > SEUIL`, la valeur publiée est `100`. Ce n'est pas une mesure réelle de l'humidité du sol.

## 4. 🚰 Commander la pompe (test downlink)

Sans passer par Node-RED, en bas de la fenêtre :

1. Choisir le format **Plaintext**.
2. Topic : `LogicelsLibres/Sarra/cmd`
3. Saisir le message :

| Message | Effet |
|---|---|
| `on` ou `true` | ▶️ Allumer la pompe |
| `off` ou `false` | ⏹️ Éteindre la pompe |

4. Cliquer sur le bouton d'envoi (flèche verte).
5. Vérifier la réception dans le **Moniteur série** d'Arduino (115200 bauds).

> [!WARNING]
> La pompe ne doit jamais tourner à sec. Le broker étant public, débrancher l'alimentation de la pompe après les essais.
