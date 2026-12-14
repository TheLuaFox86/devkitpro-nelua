mkdir -p $HOME/.dkp_nelua
cp -r ./* $HOME/.dkp_nelua

echo "export DKP_NELUA=\"${HOME}/.dkp_nelua\"" \
" " >> $HOME/.bashrc