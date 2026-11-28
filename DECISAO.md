# Decisões de projeto

## 1. Por que a base é abstrata?

Porque não existe um veículo genérico chegando à oficina: o que chega é sempre um carro, 
uma moto ou um caminhão. Todos têm placa e ano (atributos gauradados na base) e todos 
respondem aos métodos `tipo()`, `detalhe()` e `custoRevisao()`, mas cada um do seu jeito, 
e a base não tem uma resposta certa para isso. Se ela tivesse um corpo padrão, uma classe 
derivada nova que não sobrescrevesse as funções virtuais herdaria o valor sem aviso e a 
oficina iria cobrar um preço errado. Como é pura, o compilador obriga cada derivada a sobrescrita
e impede a criação de um `Veiculo` genérico.

## 2. Por que cada herança é da forma que é?

- **Pública** (`Carro`, `Moto` e `Caminhao` de `Veiculo`): os três são veículos e
  podem ser usados em qualquer lugar que espere um `Veiculo`, permitindo ao
  pátio guardar todos juntos e chamar as funções virtuais.
- **Múltipla** (`Carro` de `Veiculo` e de `Revisavel`): carro é um veículo e
  também cumpre o contrato de revisão por quilometragem, enquanto moto e caminhão não.
  `Revisavel` não tem nenhum dado, então herdar dela não traz conflito de estado.
- **Privada** (`Patio` de `std::vector<std::unique_ptr<Veiculo>>`): Ninguém de fora deve poder
  inserir no meio da fila, apagar ou trocar um veículo, apenas estacionar, ver quantos
  há e se está vazio. Reexpus com `using` apenas `empty` e `size`, que são
  consultas de estado. Deixei de expor as operações de inserção e remoção e todas as que permitem
  mexer na fila sem passar por `estaciona()`.

## 3. Quem é dono de quê?

- **`Patio`** é dono dos veículos: guarda `std::vector<std::unique_ptr<Veiculo>>`.
  Quando é destruído, cada ponteiro inteligente destrói o seu veículo pelo
  destrutor virtual da base. A posse está escrita no tipo.
- **`Carro`** é dono de `Motor`: o motor é membro por valor, não por ponteiro, logo, nasce e morre junto
  com o carro.
- Os objetos locais do `main` (seções 2 e 3) pertencem ao escopo onde foram criados e são destruídos no
  fim do bloco.

Não há `new` nem `delete` no código: os objetos são criados com
`std::make_unique` e liberados pelo `unique_ptr`.

## 4. Por que cada operador é membro ou livre?

- **`operator<<`** é livre porque o operando da esquerda é o `ostream`, que
  vem da biblioteca padrão e não é uma classe do código. Como membro, ele teria que
  estar dentro do `ostream`.
- **`operator+=`** de `Carro` é membro porque altera o objeto da esquerda (o carro
  que roda mais quilômetros) e devolve `Carro&`, o próprio objeto, como o `+=` embutido.

## Mudanças em relação ao tema da Unidade I

- Foi retirada a classe `Pessoa`: a hierarquia pedida não precisava dela, e a
  agregação não é um requisito deste trabalho.
- Foi acrescentada a classe `Caminhao`, para ter três tipos diferentes no pátio
  (R10).
- O tema deixou de ser uma oficina de bairro e passou a ser uma oficina de grande
  porte, que atende carros, motos e caminhões.

## Uso de assistente de IA

- **Assistente usado:** Claude (Anthropic).
- **Para quê:** a partir do meu código da Unidade I (`Carro`, `Motor` e `Pessoa`),
  o assistente propôs a hierarquia deste trabalho e esboçou as classes (especialemnte as novas),
  o `contrato.hpp`, o `CMakeLists.txt` e o `Makefile`; ajudou com o README, e organizou este texto
  a partir das respostas que eu ditei. Eu testei, ajustei e integrei tudo no repositório.
- **O que ele errou:**
  - Acrescentou o caminhão sem ajustar o tema, que continuava "oficina de
    bairro"; reescrevi a história no README.
  - O desenho inicial tinha só duas concretas, o que não cobria os três tipos pedidos no R10;
    foi preciso acrescentar Caminhao.
  - Não lembrou de informar a retirada de `Pessoa` e o acréscimo de `Caminhao`.