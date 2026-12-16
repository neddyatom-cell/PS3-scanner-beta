# Validação desta entrega

- Arquivo ZIP: criado e verificado com `unzip -t`.
- Sintaxe C++: passou em `g++ -std=c++11 -Wall -Wextra -Werror -fsyntax-only` usando cabeçalhos PSL1GHT simulados (teste de sintaxe no host).
- Toolchain PPU/SPU: não encontrado neste ambiente (`ppu-gcc`, `ppu-g++`, `spu-gcc`, `spu-g++`).
- Linkedição PPU: não executada.
- EBOOT.BIN / SELF / PKG: não gerados.
- Emulador ou console físico: não testados.

O teste com cabeçalhos simulados só detecta problemas básicos de sintaxe C++; não comprova compatibilidade binária ou de API com a instalação PSL1GHT do console. A saída atual usa `printf` e pode não aparecer na TV ao iniciar pelo XMB. Para um teste visual confiável, a próxima etapa é implementar o frontend RSX/TV e então gerar um PKG real com a toolchain do usuário.
