#!/usr/bin/env bash

set -e

# Terminal output colors
GREEN='\033[0;32m'
BLUE='\033[0;34m'
RED='\033[0;31m'
NC='\033[0m' # No Color

echo -e "${BLUE}==> Starting ASCII 3D Physics Sandbox installation...${NC}"

# Check for g++ compiler
if ! command -v g++ &> /dev/null; then
    echo -e "${RED}[Error] g++ compiler not found. Please install build-essential or g++.${NC}"
    exit 1
fi

# Create a temporary directory for downloading source code
TMP_DIR=$(mktemp -d)
echo -e "${BLUE}==> Downloading source code...${NC}"

# Replace with your actual GitHub repository URL
GIT_REPO="https://github.com/YOUR_USERNAME/ascii-3d-physics-sandbox.git"

git clone --depth 1 "$GIT_REPO" "$TMP_DIR" > /dev/null 2>&1 || {
    echo -e "${RED}[Error] Failed to clone the repository.${NC}"
    rm -rf "$TMP_DIR"
    exit 1
}

cd "$TMP_DIR"

# Build the project
echo -e "${BLUE}==> Compiling project...${NC}"
if [ -f "Makefile" ]; then
    make > /dev/null 2>&1
else
    g++ src/game/game.cpp src/map/map.cpp src/Physics/Physics.cpp -I src/map -I src/Physics -o game -lncurses
fi

if [ ! -f "game" ]; then
    echo -e "${RED}[Error] Compilation failed. Ensure ncurses (libncurses5-dev) is installed.${NC}"
    rm -rf "$TMP_DIR"
    exit 1
fi

# Install binary to system path
INSTALL_DIR="/usr/local/bin"
BINARY_NAME="ascii-game"

echo -e "${BLUE}==> Installing executable to $INSTALL_DIR/$BINARY_NAME...${NC}"

if [ -w "$INSTALL_DIR" ]; then
    mv game "$INSTALL_DIR/$BINARY_NAME"
else
    echo -e "${BLUE}Sudo privileges required to move binary to $INSTALL_DIR:${NC}"
    sudo mv game "$INSTALL_DIR/$BINARY_NAME"
fi

# Clean up temporary files
rm -rf "$TMP_DIR"

echo -e "${GREEN}====================================================${NC}"
echo -e "${GREEN}  Installation completed successfully! 🎉${NC}"
echo -e "${GREEN}  You can now run the game from anywhere:${NC}"
echo -e "${GREEN}    $ ascii-game${NC}"
echo -e "${GREEN}====================================================${NC}"
