#!/bin/bash

echo "🔧 Installation des bibliothèques Allegro..."
sudo apt update
sudo apt install -y liballegro5-dev liballegro-ttf5-dev liballegro-primitives5-dev liballegro-font5-dev liballegro-image5-dev

echo "🌐 Configuration du DISPLAY (WSL ou Linux graphique)..."
export DISPLAY=${DISPLAY:-:0}

echo "🧹 Nettoyage et compilation du projet..."
make clean
make

if [ $? -eq 0 ]; then
    echo "🚀 Exécution du jeu..."
    ./bin/arkanoid
else
    echo "❌ Erreur de compilation. Vérifie les messages ci-dessus."
fi
