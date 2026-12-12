# Controle de pompage solaire ESP32

Projet Arduino pour ESP32 permettant de piloter une pompe solaire, surveiller le niveau d'un reservoir, mesurer le debit et enregistrer les statistiques de fonctionnement.

## Fonctionnalites

- Mode automatique ou manuel
- Demarrage automatique en fonction du niveau du reservoir
- Arret automatique lorsque le reservoir est plein
- Mesure du niveau avec un capteur ultrason AJ-SR04M
- Mesure du debit avec un debitmetre a impulsions
- Mesure du courant et de la puissance avec un module INA219
- Mesure de la tension de batterie
- Protection contre les surintensites
- Protection contre le manque d'eau
- Affichage LCD I2C 20 x 4
- Boutons physiques, LEDs et buzzer
- Interface web accessible depuis le point d'acces Wi-Fi de l'ESP32
- Statistiques quotidiennes et hebdomadaires conservees dans la flash
- Mise a jour du firmware OTA depuis l'interface web

## Materiel

- ESP32
- Relais pour la pompe
- Capteur ultrasonique AJ-SR04M
- Debitmetre a impulsions
- Module INA219
- Diviseur resistif pour la mesure de la tension batterie
- Ecran LCD 20 x 4 I2C, adresse par defaut `0x27`
- Trois boutons
- Trois LEDs
- Buzzer

## Brochage

Les broches sont definies dans `Projet_pompage_esp32_a/Config.h`.

| Fonction | GPIO ESP32 |
|---|---:|
| Debitmetre | 27 |
| Tension batterie | 34 |
| Trig ultrason | 4 |
| Echo ultrason | 5 |
| Relais pompe | 18 |
| Buzzer | 19 |
| Bouton mode | 33 |
| Bouton demarrage | 25 |
| Bouton arret | 26 |
| LED automatique | 14 |
| LED pompe | 12 |
| LED Wi-Fi | 13 |
| SDA I2C | 21 |
| SCL I2C | 22 |

## Structure du projet

```text
Projet_pompage_esp32_a/
|-- Projet_pompage_esp32_a.ino
|-- Config.h
|-- Hmi.cpp / Hmi.h
|-- UltrasonicSensor.cpp / UltrasonicSensor.h
|-- FlowMeter.cpp / FlowMeter.h
|-- PumpController.cpp / PumpController.h
|-- DryRunGuard.cpp / DryRunGuard.h
|-- StatsStorage.cpp / StatsStorage.h
|-- LcdDisplay.cpp / LcdDisplay.h
|-- WebUI.cpp / WebUI.h
|-- WebPage.h
`-- OtaUpdater.cpp / OtaUpdater.h
```

## Bibliotheques Arduino

Installer les bibliotheques suivantes depuis le gestionnaire de bibliotheques Arduino IDE :

- `Adafruit INA219`
- `LiquidCrystal I2C`

Le gestionnaire de bibliotheques fournit egalement les dependances necessaires a Adafruit.

## Compilation et televersement

1. Installer le paquet ESP32 depuis le gestionnaire de cartes Arduino IDE.
2. Ouvrir `Projet_pompage_esp32_a/Projet_pompage_esp32_a.ino`.
3. Selectionner une carte ESP32, par exemple `ESP32 Dev Module`.
4. Selectionner le port serie correspondant a l'ESP32.
5. Regler les options de partition pour permettre les mises a jour OTA.
6. Compiler et televerser le programme.

Avant utilisation, adapter les valeurs de [Config.h](Projet_pompage_esp32_a/Config.h) :

- credentials du point d'acces Wi-Fi
- distances minimale et maximale du reservoir
- rapport du diviseur de tension
- impulsions par litre
- broches
- courant nominal
- resistance du shunt
- adresse I2C du LCD

La configuration Wi-Fi par defaut est :

```text
SSID : ESP32-Pompage-AP
Mot de passe : 12345678
```

Dans l'interface web, remplacer le mot de passe par une valeur privee avant une utilisation ou une publication publique.

## Utilisation

Apres le demarrage :

1. Connecter un ordinateur ou un telephone au Wi-Fi `ESP32-Pompage-AP`.
2. Ouvrir `http://192.168.4.1/` dans un navigateur.
3. Utiliser les boutons de l'interface pour changer de mode ou commander la pompe.
4. Synchroniser l'heure avec le navigateur pour afficher les statistiques journalieres.

L'interface affiche notamment :

- tension batterie
- niveau du reservoir
- volume total
- debit
- courant
- puissance
- statistiques quotidiennes et hebdomadaires
- protections declenchees

## Mise a jour OTA

Depuis l'interface web :

1. Compiler le firmware dans Arduino IDE.
2. Selectionner ou localiser le fichier `.bin` genere.
3. Utiliser la section de mise a jour OTA de la page web.
4. Envoyer le fichier `.bin`.

Avant l'ecriture du firmware, le programme coupe immediatement la pompe et sauvegarde les statistiques. L'ESP32 redemarre automatiquement apres une mise a jour reussie.

## Securite

> Le relais peut mettre sous tension une pompe ou un dispositif a voltage secteur. L'installation electrique doit etre realisee par une personne competente et conforme aux normes locales.

- Couper toute alimentation avant la modification du relais ou du cablage.
- Verifier la polarite du courant INA219.
- Configurer correctement la resistance du shunt.
- Verifier les calibres du diviseur de tension.
- Ne lancer une pompe que si les protections contre le manque d'eau et les surintensites sont valides.
- Tester d'abord le programme avec une charge peu risquee.
