#!/usr/bin/env bash
# V1: faz as tres quebras num COPIA temporaria do projeto (o repositorio nao e
# tocado) e grava o que o compilador disse em provas/saida_quebras.txt.
# Rode da raiz do projeto:  bash provas/quebras.sh
set -u
RAIZ="$(cd "$(dirname "$0")/.." && pwd)"
SAIDA="$RAIZ/provas/saida_quebras.txt"
TMP="$(mktemp -d)"
trap 'rm -rf "$TMP"' EXIT
PORTAO="-std=c++17 -Wall -Wextra -Wpedantic -Wshadow -Wold-style-cast -Wcast-align -Wconversion -Wsign-conversion -Wnon-virtual-dtor -Wdouble-promotion -Wformat=2 -Werror"

copia() { rm -rf "$TMP/p"; mkdir -p "$TMP/p"; cp -r "$RAIZ/include" "$RAIZ/src" "$TMP/p/"; }

{
echo "##### QUEBRA 1: Historico<Veiculo*> (T que as restricoes proibem)"
copia
cat > "$TMP/p/q1.cpp" <<'CPP'
#include "oficina/historico.hpp"
#include "oficina/veiculo.hpp"
int main() { oficina::Historico<oficina::Veiculo*> h; (void)h; }
CPP
g++ $PORTAO -I"$TMP/p/include" -c "$TMP/p/q1.cpp" -o /dev/null 2>&1
echo

echo "##### QUEBRA 2: if constexpr -> if comum em historico.hpp (main instancia double e std::string)"
copia
sed -i 's/if constexpr/if/g' "$TMP/p/include/oficina/historico.hpp"
g++ -std=c++17 -I"$TMP/p/include" -c "$TMP/p/src/main.cpp" -o /dev/null 2>&1
echo

echo "##### QUEBRA 3: valor novo em enum class recusa, sem tratar no switch de descrever()"
copia
sed -i 's/ano_fora_da_faixa$/ano_fora_da_faixa,\n    placa_duplicada/' "$TMP/p/include/oficina/erro.hpp"
g++ $PORTAO -I"$TMP/p/include" -c "$TMP/p/src/erro.cpp" -o /dev/null 2>&1
} > "$SAIDA"

echo "Gravado em $SAIDA  (repositorio intacto)"