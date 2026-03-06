# Pong em C com Raylib

Projeto simples de **Pong** desenvolvido em **C** utilizando a biblioteca **Raylib**.  
Este projeto foi criado com o objetivo de **estudo de programação gráfica, estruturas em C e lógica de jogos**.

---

## Descrição

Este projeto implementa uma versão básica do clássico jogo **Pong**, onde:

- O jogador controla a barra da esquerda
- Uma **BOT simples** controla a barra da direita
- A bola quica nas paredes e nas barras
- O placar é atualizado sempre que a bola passa por um dos lados

O jogo roda em uma janela gráfica utilizando a biblioteca **Raylib**.

---

## Como Compilar e Executar

### Pré-requisitos

Instale o compilador GCC e a biblioteca Raylib.

Exemplo no Linux (Fedora):

```
sudo dnf up
sudo dnf install gcc libraylib-dev
```

---

### Compilação Manual

Compile o programa com:

```
gcc main.c -o game -lraylib
```

Depois execute:

```
./game
```

---

### Usando o Script make.sh

```
sh make.sh
```