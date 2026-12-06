#!/usr/bin/env bash
# limpa e compila
make clean && make

# para cada arquivo de entrada, compara as diferenças entre as saídas
for entrada in tests/*.in; do
    esperado="${entrada%.in}.out"

    # se não tem saída, imprime isso e continua
    if [ ! -f "$esperado" ]; then
        echo "SEM SAÍDA ESPERADA: $entrada"
        continue
    fi

    # se tem saída, compara com diff, e valida se passou ou não
    if ./bin/eventos < "$entrada" | diff -Z "$esperado" -; then
        echo "PASSOU: $entrada"
    else
        echo "FALHOU: $entrada"
    fi
done