# 🎬 Simulated Profesional Work - EPIKODI: Lidea

Welcome to **Lidea**!This project is the Simulated Profesional Work (or SPW for short) project we chose to do. Its aim is to recreate the Kodi application.
👨‍💻 By Louis PERSIN and Lilian BAZANTAY
## 🛠️ Technologies

This project will feature multiple technologies allowing for it to run smoothly and efficiently.

 - ⚙️ Core: C++ with GTK graphical libraries and the MPV library to allow to output videos and audios.
 - 🗄️ Database: SQLite
 - 📦 Environnement management and build: Nix and Makefile
 - 🌐 Communication: Curl

## ✨ Functionalities

 - 🎥🎵🖼️ Video/Audio/Picture output
 - 👤 User system and personalized data depending on it
 - 📡 NAS connexion and streaming

## 🗃️ Database schemas

The application will contain its own database to allow the user to download videos. It will follow a strict schema that contains every useful information in regards to it.Each data is stored as a string and can change depending on multiple factors.

|   User     |  Video     |  Image     |  Audio     |
|  :--:      | :---:      | :---:      | :---:      |
|  id        | id         | id         | id         |
|  name      | name       | name       | name       |
|  languages | languages  |            | languages  |
|  password  |            |            |            |
|            | desc       | desc       | desc       |
|  PATH      | uri        | uri        | uri        |
|            | genres     |            | genres     |
|            | isLocal    | isLocal    | isLocal    |
|            | subtitles  |            |            |
|            | duration   |            | duration   |
|            | size       | size       | size       |
|            | preview    |            |            |
|            | isAdult    | isAdult    | isAdult    |
|            | date       | date       | date       |
|            | view_count | view_count | view_count |

