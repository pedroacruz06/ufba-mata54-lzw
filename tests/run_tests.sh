#!/usr/bin/env bash
# Testes de ida e volta, erros e desempenho. Execute: make test
set -u
tool="$(cd "$(dirname "$0")/.." && pwd)/lzw_tool"
dir="$(mktemp -d)"
trap 'rm -rf "$dir"' EXIT
cd "$dir" || exit 1
fail=0

: > vazio
printf 'A' > um_byte
printf 'ABABABA' > kwkwk
head -c 20000000 /dev/zero > repetido
head -c 20000000 /dev/urandom > aleatorio
seq 1 2000000 > texto
for i in $(seq 0 255); do printf "\\$(printf '%03o' "$i")"; done > todos_bytes
# tamanhos próximos ao momento em que o dicionário enche
for n in $(seq 3830 3850) $(seq 5400 5420); do head -c "$n" aleatorio > "borda_$n"; done

for f in *; do
    if "$tool" --com "$f" ../"$(basename "$dir")"/"$f".lzw &&
       "$tool" --desc "$f".lzw "$f".out && cmp -s "$f" "$f".out; then
        case $f in borda_*) ;; *)
            echo "ok    $f: $(stat -c%s "$f") -> $(stat -c%s "$f".lzw) bytes" ;;
        esac
    else
        echo "FALHA $f"; fail=1
    fi
done

# modo debug gera a mesma saída
"$tool" --debug --com kwkwk d.lzw > rastro_com && cmp -s d.lzw kwkwk.lzw &&
"$tool" --debug --desc d.lzw d.out > rastro_desc && cmp -s d.out kwkwk &&
    echo "ok    debug" || { echo "FALHA debug"; fail=1; }

expect_error() {
    "$tool" "$@" > /dev/null 2> erro
    local status=$?
    if [ "$status" -eq 1 ] && [ -s erro ]; then echo "ok    erro: $*"
    else echo "FALHA erro esperado: $*"; fail=1; fi
}
head -c 100 texto.lzw > truncado
{ cat kwkwk.lzw; printf 'x'; } > excedente
{ head -c 15 kwkwk.lzw; printf '\377\377\377\377\377\377'; } > codigo_ruim
expect_error
expect_error --xyz kwkwk s
expect_error --com --debug kwkwk s
expect_error --com inexistente s
expect_error --com kwkwk kwkwk
expect_error --desc texto s
expect_error --desc vazio s
expect_error --desc truncado s
expect_error --desc excedente s
expect_error --desc codigo_ruim s

exit $fail
