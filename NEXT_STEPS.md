# Próximas etapas técnicas

1. Confirmar build PPU e geração de EBOOT.BIN com a versão real do PSL1GHT do usuário.
2. Substituir saída de depuração por interface RSX/TV com lista navegável via DualShock 3.
3. Implementar SHA-256 incremental em blocos, sem carregar arquivos inteiros na RAM.
4. Implementar validadores estruturais independentes para PKG, PUP, SFO, ELF e SELF.
5. Adicionar seleção automática de `/dev_usb000` a `/dev_usb007` e navegação segura de diretórios.
6. Implementar banco local de hashes e classificador explicável.
7. Criar conjunto de arquivos de teste benignos, truncados, renomeados e malformados; medir falsos positivos.
8. Só então ampliar a leitura para caminhos do HDD interno, sem tocar em áreas críticas do sistema.
