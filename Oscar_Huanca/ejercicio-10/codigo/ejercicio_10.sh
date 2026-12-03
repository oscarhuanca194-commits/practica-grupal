#!/bin/bash
# 10.- Instalar zsh, powerlevel10K y neovim con los plugins bat, lsd, sudo resaltador de sintaxis, y autocompletado de comandos.

# Instalación de paquetes base
sudo apt update && sudo apt install -y zsh neovim bat lsd git curl fonts-powerline

# Instalación de Oh My Zsh, tema Powerlevel10k y plugins
git clone https://github.com/zsh-users/zsh-syntax-highlighting.git/zsh-users/zsh-autosuggestions.git/romkatv/powerlevel10k.git/ohmyzsh/ohmyzsh.git ~/.oh-my-zsh
cp ~/.oh-my-zsh/templates/zshrc.zsh-template ~/.zshrc
git clone --depth=1 https://github.com ~/.oh-my-zsh/custom/themes/powerlevel10k
git clone https://github.com ~/.oh-my-zsh/custom/plugins/zsh-autosuggestions
git clone https://github.com ~/.oh-my-zsh/custom/plugins/zsh-syntax-highlighting

# Configuración en ~/.zshrc
sed -i 's/ZSH_THEME="robbyrussell"/ZSH_THEME="powerlevel10k\/powerlevel10k"/' ~/.zshrc
sed -i 's/plugins=(git)/plugins=(git sudo zsh-autosuggestions zsh-syntax-highlighting)/' ~/.zshrc
echo 'alias ls="lsd"' >> ~/.zshrc
echo 'alias cat="bat"' >> ~/.zshrc
