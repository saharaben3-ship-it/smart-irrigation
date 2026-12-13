# 🗄️ Configuration et utilisation d'InfluxDB

[← Accueil](../README.md)

![InfluxDB](https://img.shields.io/badge/InfluxDB-1.8.10_OSS-22ADF6?logo=influxdb&logoColor=white)
![Licence](https://img.shields.io/badge/Licence-MIT-green)

**InfluxDB** est une base de données de séries temporelles. Elle conserve l'historique des mesures des capteurs envoyées par Node-RED.

```mermaid
flowchart LR
    A[ESP32-S3] -->|MQTT| B[Node-RED]
    B -->|influxdb out| C[(base irrigation)]
    C --> D[temp]
    C --> E[hum]
    C --> F[soil]
```

---

## 1. 📦 Installation (Windows)

Version utilisée : **InfluxDB 1.8.10**.

1. Télécharger le [ZIP officiel pour Windows](https://dl.influxdata.com/influxdb/releases/influxdb-1.8.10_windows_amd64.zip).
2. Extraire son contenu dans `C:\influxdb`.

## 2. ▶️ Démarrer le serveur

Ouvrir un terminal dans le dossier qui contient `influxd.exe` :

```powershell
cd C:\influxdb
.\influxd.exe
```

> [!IMPORTANT]
> Laisser cette fenêtre ouverte : la fermer arrête la base de données.

> [!TIP]
> Si l'extraction a créé un sous-dossier (par exemple `influxdb-1.8.10-1`), y entrer avant de lancer la commande.

## 3. 🏗️ Créer la base

Ouvrir un **deuxième** terminal dans le même dossier et lancer le client :

```powershell
.\influx.exe -precision rfc3339
```

L'option `-precision rfc3339` affiche des dates lisibles (heure UTC). Puis taper :

```sql
CREATE DATABASE irrigation
SHOW DATABASES
```

La base `irrigation` doit apparaître dans la liste.

## 4. 🔗 Liaison avec Node-RED

Réglages du nœud `influxdb out` :

| Paramètre | Valeur |
|---|---|
| Version | `1.x` |
| Hôte | `localhost` |
| Port | `8086` |
| Database | `irrigation` |
| Measurement | `temp`, `hum` ou `soil` (un nœud par mesure) |

## 5. 🔍 Vérifier les données

Une fois l'ESP32 et Node-RED en marche, dans `influx.exe` :

```sql
USE irrigation
SHOW MEASUREMENTS
SELECT * FROM temp ORDER BY time DESC LIMIT 5
SELECT * FROM hum ORDER BY time DESC LIMIT 5
SELECT * FROM soil ORDER BY time DESC LIMIT 5
```

| Commande | Résultat |
|---|---|
| `SHOW MEASUREMENTS` | liste `hum`, `soil`, `temp` |
| `SELECT ... LIMIT 5` | les 5 dernières mesures |

## 6. 🛠️ Dépannage

| Problème | Solution |
|---|---|
| `influxd.exe` non reconnu | Vérifier le dossier et écrire `.\` devant la commande |
| `database not found` | Créer la base avec le nom exact : `irrigation` |
| Connexion refusée | Vérifier que `influxd.exe` tourne toujours |
| Aucune mesure | Vérifier l'ESP32, puis **Deploy** dans Node-RED |
