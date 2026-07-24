# 🌐 Client/Serveur réseau en C (TCP & UDP)

Projet réalisé dans le cadre des travaux pratiques de **Réseaux** (Licence d'Informatique 2ème année). 

Il regroupe une implémentation complète de communications réseau en C via l'API , couvrant les modes **orienté connexion (TCP)** et **non orienté connexion (UDP)**, ainsi que la gestion de clients multiples via la création de processus fils (`fork`).

## 🛠️ Fonctionnalités

### 1. Mode TCP (`SOCK_STREAM`)
* **Serveur TCP Multi-clients (`server_tcp.c`) :** 
  * Écoute sur le port `9600`.
  * Gestion de la concourance grâce à `fork()` : chaque nouveau client accepté est pris en charge par un processus fils indépendant.
  * Envoi d'un message d'accueil et d'acquittements (*ACK*) à la réception des données.
* **Client TCP (`client_tcp.c`) :**
  * Connexion au serveur via son nom d'hôte ou son IP.
  * Boucle interactive de lecture de la saisie utilisateur (`stdin`) et envoi en continu avec attente de l'acquittement[cite: 3].

### 2. Mode UDP (`SOCK_DGRAM`)
* **Serveur UDP (`server_udp.c`) :** Attente et réception de datagrammes en mode non connecté (`recvfrom`).
* **Client UDP (`client_udp.c`) :** Saisie d'un message et envoi ponctuel d'un datagramme au serveur (`sendto`).

## 🚀 Compilation et Exécution

### Compilation
Tu peux compiler les différents programmes avec `gcc` :

```bash
# Compilation des programmes TCP
gcc -o client_tcp client_tcp.c
gcc -o server_tcp server_tcp.c

# Compilation des programmes UDP
gcc -o client_udp client_udp.c
gcc -o server_udp server_udp.c
