# Oficina Central

Projeto das Unidades II e III (v2.0) de Programação Orientada a Objetos (UFPB, 2026.2).

## O tema

A Oficina Central é uma oficina de grande porte, no centro da cidade, que atende
veículos de portes bem diferentes: carros, motos e caminhões. Todo veículo que
entra tem placa, ano e um custo de revisão, mas cada tipo calcula esse custo à sua
maneira: o carro pela potência do motor, a moto pela cilindrada e o caminhão pela
capacidade de carga. O carro, além disso, carrega um motor que nasce e morre com
ele e cumpre o contrato de revisão periódica, pedindo revisão a cada 10 mil
quilômetros rodados.

O pátio da oficina guarda os veículos e é dono deles: quando o pátio é destruído,
todos os veículos são destruídos junto. Ninguém de fora pode inserir no meio da fila,
apagar ou trocar um veículo: só se estaciona no fim e se consulta. O programa de
demonstração percorre o pátio, usa os operadores das classes e prova, com
contadores, que nenhum objeto ficou para trás.

## Como compilar e rodar

Requisitos: CMake 3.16 ou superior e um compilador C++17 (GCC ou Clang).

```
make            # configura e compila
make roda       # compila e executa a demonstração
make verifica   # compila sob -Werror, roda e confere que a última linha é vivos=0
make limpa      # apaga a pasta build/
```

## As classes

| Classe | Papel | Forma de herança |
|--------|-------|------------------|
| `Veiculo` | Base abstrata (R5): placa, ano e a moldura `ficha()` | Raiz da hierarquia |
| `Revisavel` | Interface pura (R6): contrato de quem pode ser revisado | Nenhuma (sem dados) |
| `Carro` | Concreta `final` (R7, R8): carro com motor e controle de quilometragem | Pública de `Veiculo` e pública de `Revisavel` (múltipla) |
| `Moto` | Concreta `final` (R7): moto com cilindradas | Pública de `Veiculo` |
| `Caminhao` | Concreta `final` (R7): caminhão com capacidade de carga | Pública de `Veiculo` |
| `Patio` | Coleção dona dos veículos (R9) | Privada de `std::vector<std::unique_ptr<Veiculo>>` |
| `Motor` | Motor de um carro | Nenhuma: é membro de `Carro` (composição) |

## Unidade III (v2.0)

| Arquivo | O que tem |
|---------|-----------|
| `include/oficina/historico.hpp` | `Historico<T>` (T1-T3): template de classe, `static_assert` e `if constexpr` |
| `include/oficina/contador_crtp.hpp` | `contador_de_instancias<T>` (T4): CRTP, usado por `Carro`, `Moto` e `Caminhao` |
| `include/oficina/erro.hpp`, `src/erro.cpp` | hierarquia de exceções, `optional`, `variant` e o par `interpretar_cadastro`/`exigir_cadastro` (E1-E4) |
| `provas/quebras.sh` | refaz as três quebras de propósito numa cópia temporária e grava a saída do compilador |

## Saída de `make roda`

```
=== 1. o acervo polimorfico ===
  Carro ABC-1234 (2020) | motor 150cv flex, 0 km desde a revisao | revisao R$ 375.00
  Moto MOT-0001 (2022) | 160cc | revisao R$ 112.00
  Caminhao CAM-7777 (2015) | carga 8000kg | revisao R$ 700.00
  veiculos no patio: 3 | revisao de todos: R$ 1187.00

=== 2. os operadores ===
  Carro DEF-5678 (2018) | motor 110cv alcool, 0 km desde a revisao | revisao R$ 315.00
  depois de rodar 10500 km: Carro DEF-5678 (2018) | motor 110cv alcool, 10500 km desde a revisao | revisao R$ 315.00
  precisa de revisao? sim
  apos revisao: Carro DEF-5678 (2018) | motor 110cv alcool, 0 km desde a revisao | revisao R$ 315.00

=== 3. os contadores ===
dentro do escopo: carros=1 motos=1 caminhoes=1 vivos=3 criados=7
depois do escopo: carros=0 motos=0 caminhoes=0 vivos=0 criados=7

=== 4. os templates ===
  custos      : 3 registro(s), soma 1187.00 | ultimo 700.00
  ocorrencias : 2 registro(s), 26 caractere(s) no total | ultima oleo e filtro
  sao o mesmo tipo? nao
  CRTP: Carro vivos=2 criados=5 | Moto vivos=1 criados=3 | Caminhao vivos=0 criados=2

=== 5. os erros ===
 variant (E3): uma entrada boa, varias recusadas
  ok       : Carro ABC-1234 (2020) | motor 150cv flex, 0 km desde a revisao | revisao R$ 375.00
  recusado : linha vazia  <- ""
  recusado : tipo de veiculo desconhecido  <- "bicicleta;ABC-1234;2020;150"
  recusado : placa fora do formato AAA-9999  <- "moto;ab-12;2022;160"
  recusado : ano fora de 1950..2026  <- "moto;MOT-0001;1900;160"
  recusado : faltam campos no cadastro  <- "caminhao;CAM-7777;2015"
 optional (E2): ausencia e resposta
  ultimo de historico vazio: nullopt
  ler_primeira_linha(arquivo ausente): nullopt
 o par (E4): a MESMA entrada ruim, duas promessas
  interpretar_cadastro -> responde: placa fora do formato AAA-9999
  exigir_cadastro      -> lancou: cadastro invalido: placa fora do formato AAA-9999
  exigir_primeira_linha-> lancou: nao foi possivel ler /nao/existe/cadastro.txt: No such file or directory
vivos=0
```

## Uso de assistente de IA

Registrado no `DECISAO.md`.