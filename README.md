# Compressão LZW — MATA54 (UFBA, 2026.2)

## Equipe
- Pedro (completar nome; incluir os demais componentes, se houver)

## Compilação e execução
Requer g++ 13 (C++17), apenas a biblioteca padrão.

    make
    ./lzw_tool [--debug] --com  <arquivo_entrada> <arquivo_saida>
    ./lzw_tool [--debug] --desc <arquivo_entrada> <arquivo_saida>
    make test

Erros são impressos em stderr, com código de retorno 1. A entrada deve ser um
arquivo regular. Se a operação falhar no meio, a saída parcial é removida
(um arquivo de saída que já existia pode ter sido sobrescrito).

## Versão
Largura **fixa de 12 bits** (códigos 0 a 4095).

## Estruturas de dados
**Compressão:** tabela hash própria (`src/encoder_dict.hpp`).
- Nós: dois vetores paralelos de 16384 posições, um com a chave
  `(prefixo << 8) | byte` e outro com o código. As raízes 0..255 são implícitas.
- Dispersão: multiplicativa, `(chave * 2654435761) >> 18`, em 32 bits.
- Colisões: endereçamento aberto com sondagem linear. A carga fica abaixo de 25%.
- Justificativa: busca O(1) esperada, sem alocações e com boa localidade.

**Descompressão:** vetores indexados pelo código (`src/decoder_dict.hpp`) com
prefixo, byte sufixo, primeiro byte e comprimento. O acesso é O(1), e a sequência
é reconstruída em tempo proporcional ao seu tamanho, de trás para frente.

O caso KwKwK (código igual ao próximo índice) é tratado usando o primeiro byte
da sequência anterior.

## Dicionário cheio
**Reset.** O compressor, após emitir um código, se o dicionário já tem 4096
entradas, volta às raízes e não insere nada nesse passo. O descompressor, ao ler
o código seguinte com o dicionário cheio, faz o mesmo reset antes de
interpretá-lo. Não há código de limpeza.

## Formato do arquivo comprimido

| Offset | Bytes | Campo |
|---|---|---|
| 0 | 4 | magic `LZW1` |
| 4 | 1 | versão (1) |
| 5 | 1 | largura dos códigos (12) |
| 6 | 1 | política de dicionário cheio (1 = reset) |
| 7 | 8 | tamanho original em bytes, little-endian |
| 15 | — | códigos de 12 bits |

Os códigos são gravados **MSB first**: dois códigos ocupam 3 bytes. O último byte
é completado com zeros. A leitura termina quando o tamanho original é atingido;
dados faltando ou sobrando tornam o arquivo inválido. Um arquivo vazio gera
apenas o cabeçalho. Não há soma de verificação, então nem toda corrupção do
conteúdo é detectável.

## Taxas de compressão (comprimido / original)

| Categoria | Arquivo de amostra | Original (B) | Comprimido (B) | Taxa |
|---|---|---|---|---|
| Texto | especificação em Markdown | 12206 | 7316 | 0,599 |
| Código-fonte | cabeçalhos `stl_*.h` concatenados | 1144136 | 504077 | 0,441 |
| Imagem BMP | retângulos sobre fundo branco | 2359350 | 34229 | 0,015 |
| JPG | imagem de ruído | 569999 | 818784 | 1,436 |
| PDF | mesma imagem em PDF | 404225 | 580862 | 1,437 |
| ZIP | código-fonte zipado | 180417 | 262451 | 1,455 |
| Byte repetido | 20 000 000 zeros | 20000000 | 16395 | 0,001 |
| Aleatório | `/dev/urandom` | 20000000 | ~29165000 | 1,458 |
| 1 byte | `A` | 1 | 17 | 17,0 |
| Vazio | — | 0 | 15 | — |

Dados redundantes comprimem bem (a BMP sintética é um caso muito favorável).
Dados já comprimidos ou aleatórios crescem, pois quase todo código de 12 bits
representa pouco mais de um byte. Em arquivos minúsculos o cabeçalho domina.
