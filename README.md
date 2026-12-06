# Árvore Binária

Programa desenvolvido em linguagem C que implementa uma árvore binária por meio de um TAD (`t_binary_tree`). A árvore é construída a partir de uma representação textual com parênteses, permitindo realizar operações de percurso, cálculo de altura e impressão hierárquica.

O programa utiliza alocação dinâmica de memória e funções recursivas para percorrer, localizar e liberar os nós da árvore.

## Como compilar e executar

Para compilar:

```bash
make
```

Para executar:

```bash
./arvore
```

## Entrada e saída

A entrada é composta por comandos que permitem criar e manipular a árvore.

Exemplo de entrada:

```text
create (A,(B,(),()),(C,(F,(),()),()))
pre
in
post
height C
print
exit
```

Saída dos percursos e da altura:

```text
A B C F
B A F C
B F C A
1
```

## Comandos disponíveis

- `create`: cria a árvore a partir de uma representação textual.
- `pre`: realiza o percurso em pré-ordem.
- `in`: realiza o percurso em ordem.
- `post`: realiza o percurso em pós-ordem.
- `height <n>`: calcula a altura do nó informado.
- `print`: imprime a árvore em formato hierárquico.
- `exit`: encerra o programa.

## Integrantes

- Juliana Yumi Nishimura