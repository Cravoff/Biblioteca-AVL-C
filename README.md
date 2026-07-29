# 🌳 Sistema de Gerenciamento de Biblioteca com Árvore AVL em C

Um sistema de gerenciamento de acervo via terminal (CLI) focado em alta performance e estruturação avançada de dados. O projeto utiliza uma Árvore AVL (Árvore Binária de Busca Balanceada) para garantir que as operações de busca, inserção e remoção de livros ocorram sempre em tempo logarítmico `O(log n)`.

## 🎯 Competências Abordadas

Este projeto foi desenvolvido para aprofundar o conhecimento no gerenciamento manual de memória e na implementação de estruturas de dados complexas do zero em linguagem C. As principais competências incluem:

* **Estruturas de Dados Avançadas:** Implementação de uma Árvore AVL com algoritmos automáticos de balanceamento e rotações (Esquerda, Direita, Esquerda-Direita e Direita-Esquerda).
* **Gerenciamento de Memória:** Alocação e liberação dinâmica de memória utilizando `malloc` e `free`, garantindo que não existam *memory leaks* durante a execução do programa e na deleção de nós.
* **Algoritmos de Travessia:** Uso de percursos em árvore (como *In-Order*) para listar os livros automaticamente em ordem alfabética sem a necessidade de algoritmos de ordenação externos.
* **Manipulação Segura de Strings:** Utilização de funções padrão POSIX/ANSI C (como `strcmp` e `strcpy`) garantindo a compatibilidade multiplataforma do código (Linux, Windows, macOS).

## 🛠️ Bibliotecas Utilizadas

O projeto foi construído inteiramente com a biblioteca padrão (Standard Library) da linguagem C:

* `<stdio.h>`: Para entrada e saída de dados no terminal.
* `<stdlib.h>`: Para o gerenciamento dinâmico de memória (malloc, free).
* `<string.h>`: Para a comparação e cópia das strings (títulos dos livros e nomes de autores).

## 📂 Como o Projeto Funciona

O sistema é focado no catálogo de livros e permite que um administrador gerencie o acervo através de um menu interativo com 7 opções:

1. **Adicionar Livro:** Cria um novo nó na árvore. Se a árvore desbalancear, realiza as rotações necessárias. Se o livro já existir, apenas soma a quantidade de exemplares.
2. **Remover Livro:** Encontra o livro desejado, transfere dados de usuários caso necessário (buscando o menor nó da subárvore direita em remoções complexas), deleta o nó e rebalanceia a árvore.
3. **Buscar Livro:** Realiza uma busca binária ultra-rápida mostrando o status de disponibilidade do livro.
4. **Listar Livros:** Imprime todo o catálogo em ordem alfabética.
5. **Alugar Livro:** Associa um usuário a um exemplar disponível e reduz o estoque temporário.
6. **Devolver Livro:** Exige autenticação básica para liberar o exemplar e retorná-lo ao estoque.
7. **Sair:** Limpa recursivamente toda a árvore da memória e encerra o sistema.

## 🚀 Próximos Passos e Integrações Futuras

Atualmente, o sistema conta com um verificador de hash muito rudimentar (soma de caracteres) embutido no código C para simular o login de devolução. 

**O próximo grande passo deste projeto é a Integração com Python (C as a Service):**
A arquitetura evoluirá para separar responsabilidades. O sistema de usuários será totalmente removido do C. 
1. Uma interface/API será criada em **Python**, utilizando o sistema de autenticação segura (Hash Tables + criptografia SHA-256) já desenvolvido anteriormente.
2. O código **C** será compilado como uma biblioteca compartilhada (`.so` / `.dll`).
3. O Python usará a biblioteca `ctypes` para se comunicar com o C. O Python cuidará da segurança e dos logins, enquanto o C funcionará estritamente como um "Motor de Banco de Dados" de altíssima velocidade para gerenciar a Árvore AVL dos livros.

## 💻 Como Executar (Linux/macOS)

1. Certifique-se de ter o compilador GCC instalado no seu sistema.
2. Abra o terminal na pasta do projeto e compile o código:
   ```bash
   gcc biblioteca.c -o biblioteca
