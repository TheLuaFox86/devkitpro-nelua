#install nelua
sudo apt-get install build-essential git gcc gdb lua5.3
cd nelua
make
cp nelua nelua-lua ../bin
cd ..
sudo ./bin/install-dkpnelua.sh

mkdir -p $HOME/.dkp_nelua
cp -r ./* $HOME/.dkp_nelua
rm -r $HOME/.dkp_nelua/install.sh

printf 'export DKP_NELUA="%s/.dkp_nelua"\n' "$HOME" >> "$HOME/.bashrc"
printf 'source "$DKP_NELUA/dpk_nelua-env.sh"\n' >> "$HOME/.bashrc"
