#!/bin/bash
set -e

REPO_USER="davidykmisha2015-prog"
REPO_NAME="Terminal-Sandbox-" # <-- ДОПИШИ ТУТ ТОЧНУ НАЗВУ РЕПОЗИТОРІЮ

echo "🚀 Installing Terminal Sandbox 3D..."

# Створюємо тимчасову папку для збірки
BUILD_DIR=$(mktemp -d)
cd "$BUILD_DIR"

# Завантажуємо код архівом (не вимагає git і паролів)
echo "📥 Downloading source code..."
curl -fsSL "https://github.com/${REPO_USER}/${REPO_NAME}/archive/refs/heads/main.zip" -o repo.zip

# Розпаковуємо
unzip -q repo.zip
cd "${REPO_NAME}-main"

# Компілюємо
echo "🛠️ Compiling project..."
make

# Встановлюємо виконуваний файл у систему (чи локально)
echo "📦 Installing binary..."
mkdir -p ~/.local/bin
mv game ~/.local/bin/ascii-game

# Очищаємо тимчасові файли
cd ~
rm -rf "$BUILD_DIR"

echo "✅ Done! Run 'ascii-game' in your terminal to start."
