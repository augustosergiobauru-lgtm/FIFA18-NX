# FIFA18-NX — laboratório de viabilidade independente

Projeto de pesquisa não oficial. Não reproduz nem inclui jogos da EA, seus ativos, código, executáveis, chaves, serviços ou material proprietário. Nenhuma integração com serviços da EA/Nintendo está implementada. O laboratório utiliza somente instruções e dados sintéticos originais. Não altera autenticação ou licenciamento.

## Evidências (23/12/2026)

- devkitA64 15.2.0 e libnx: NRO compilado localmente; ELF AArch64 e estrutura NRO verificados.
- Unicorn 2.1.4: 896 comparações executadas, 0 divergências. São 128 vetores determinísticos para cada operação: soma, subtração, XOR, AND, OR, multiplicação e leitura de 32 bits big-endian.
- O teste executa uma instrução PowerPC de 32 bits emulada por Unicorn e o equivalente C compilado com devkitA64, também executado por Unicorn. Uma referência Python independente verifica os resultados. Não é uma tradução pelo ReXGlue. Não cobre PPC64 completo, VMX, GPU, exceções, ABI Xbox 360 ou execução real no console.
- ReXGlue NX: documentação e configuração CMake inspecionadas. Build integral e testes próprios do SDK ainda não executados.

## Viabilidade

O SDK público descreve tradução estática PowerPC para C++, mas o backend Switch exige infraestrutura de plataforma e de GPU: devkitA64, libnx e deko3d. O CMake do fork indica que o título precisa fornecer o renderer deko3d. Suporte a ARM64 sozinho é insuficiente. O port World Cup 2014 para Windows tem infraestrutura e ajustes específicos. A discussão Xenia sobre FIFA 18 registra problemas de shaders, gráficos e salvamento. São sinais de trabalho adicional, não evidência de um port funcional.

Não há suporte comprovado ao jogo específico nem a serviços online. Os próximos marcos independentes são testes do SDK usando programas originais, ABI, memória, GPU e áudio; qualquer interoperabilidade deve preservar licenças e autenticação. Nenhum arquivo de jogo é necessário para este laboratório.

Referências:
- https://github.com/nx-mod/rexglue-sdk-nx/tree/switch
- https://github.com/HossEz/fifa-world-cup-2014-recompiled
- https://github.com/xenia-project/game-compatibility/issues/1539

## Reproduzir

Com devkitA64 + libnx instalados e binários no PATH, instalar Unicorn em ambiente Python de testes: `python -m pip install -r requirements.txt`. Execute `python tests/compare.py` e `make -j2`. Valide o pacote com `python tests/verify_nro.py FIFA18NX-Lab.nro`.

O NRO contém sete verificações independentes de sanidade no próprio console, não os 896 casos emulados. No Switch, confira o resultado 7/7 e pressione + para sair. Teste físico ainda pendente.
