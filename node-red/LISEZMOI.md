📊 Configuration Node-RED
1. Modules à installer (Manage Palette)

@flowfuse/node-red-dashboard (pour les jauges et le bouton)

node-red-contrib-influxdb (pour la sauvegarde des données)

2. Connexion MQTT

Serveur : broker.emqx.io

Port : 1883

Topics configurés :

LogicelsLibres/Sarra/temp (Température)

LogicelsLibres/Sarra/hum (Humidité)

LogicelsLibres/Sarra/soil (Humidité du sol)

LogicelsLibres/Sarra/cmd (Commande Pompe)

3. Flux Uplink (Capteurs ➔ Dashboard + Base de données)
Répéter cette structure pour les 3 capteurs (temp, hum, soil) :

Nœud mqtt in : relié au topic correspondant.

Nœud change :

Set msg.payload = $number(msg.payload) (pour convertir le texte en nombre).

Nœud gauge :

Group : Smart Irrigation - LLOPi4S7

Label : Température (ou 
Humidité
, Sol)

Range : -10 à 50 (Temp) / 0 à 100 (Hum/Sol)

Unit : °C (Temp) / % (Hum/Sol)

Nœud 
chart
 :

Relié à la même sortie que la jauge (pour afficher la courbe).

Nœud influxdb out :

Version : 1.x

Host : localhost:8086

Database : irrigation

Measurement : temp / hum / soil

Relier ce nœud à la sortie du nœud change.

4. Flux Downlink (Contrôle de la pompe)

Nœud switch (Dashboard) : Label Water pump

Nœud mqtt out :

Topic : LogicelsLibres/Sarra/cmd

Relier le switch directement au mqtt out.

5. Ordre de câblage (De gauche à droite)

Pour l'envoi des données : mqtt in ➔ change ➔ gauge ET ➔ chart ET ➔ influxdb out.

Pour la commande : switch ➔ mqtt out.

6. Déploiement

Cliquer sur Deploy.

Ouvrir le Dashboard : http://localhost:1880/dashboard.

