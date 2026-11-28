<p align="right">
  <a href="#-ed2--red-black-trees">🇺🇸 English</a> ·
  <a href="#-ed2--árvores-rubro-negras">🇧🇷 Português</a>
</p>

# 📘 ED2 — Red-Black Trees

Practice project for **Data Structures II** — a self-balancing Red-Black Tree in C++ built on an abstract `Tree<T>` interface (node colors, parent pointers, the insertion fix-up with Cases 1, 2 and 3, the removal fix-up with Cases 1 to 4, traversals, tree drawing with colors, a validity checker and an optional fix-up log).

> Federal Institute of Education, Science and Technology of Triângulo Mineiro — Campus Patrocínio
> Course: Systems Analysis and Development Technology — 4th Term — Evening
> Curricular Unit: Data Structures II
> Professor: Júnio Moreira

---

## 📁 Project Structure

```
ed2-red-black-tree-cpp/
├── cmake-build-debug/
├── include/
│   ├── LinkedQueue.h
│   ├── Queue.h
│   ├── RedBlackTree.h
│   └── Tree.h
├── src/
│   └── RedBlackTreeTest.cpp
├── .gitignore
├── CMakeLists.txt
├── main.cpp
├── README.md
├── External Libraries/
└── Scratches and Consoles/
```

The tree lives in `include/` and is **header-only** (templates). The test suite is in `src/RedBlackTreeTest.cpp` and follows the same pattern as the other projects: each test prints the `Expected` value next to the real one.

| File | Responsibility |
|---|---|
| `Tree.h` | Pure abstract interface `Tree<T>` and the `PrintStrategy` enum. Shared with the BST and the AVL tree. |
| `RedBlackTree.h` | `RedBlackTree<T>`: `struct Node` (item, left, right, **parent**, **color**), color helpers, `transplant`, the rotations, `fixInsert`, `fixRemove`, `isValid` and the public API. |
| `Queue.h` / `LinkedQueue.h` | Queue used by the breadth-first (level-order) traversal. |
| `RedBlackTreeTest.cpp` | Tests for insertion, the fix-up cases, removal, balancing, a stress test with validity checks, duplicates, `insertRandom`, `clear` and `std::string` items. |

> **About the `Node`:** compared with the AVL node, it stores a **color** and a **parent pointer** instead of a height. A new node always starts **RED**, which never breaks the black-height property.

---

## 📝 The Five Properties

| # | Property |
|---|---|
| 1 | Every node is RED or BLACK. |
| 2 | The root is BLACK. |
| 3 | A RED node never has a RED child (no two reds in a row). |
| 4 | Every path from a node down to its null leaves has the **same number of BLACK nodes** (the black-height). |
| 5 | Null leaves (`nullptr`) are considered BLACK. |

Together they guarantee that the height never exceeds `2 · log₂(n + 1)`.

---

## 📝 Operations

`n` is the number of nodes. Thanks to the properties, the height is always O(log n).

| Operation | Technique | Complexity |
|---|---|---|
| `insert` | Iterative BST insertion of a RED leaf, then `fixInsert` walking up with parent pointers; duplicates are ignored | O(log n) |
| `search` | Same as the BST, over a tree that is always balanced | O(log n) |
| `remove` | BST removal (successor with two children), then `fixRemove` only if a BLACK node was removed | O(log n) |
| `rotateRight` / `rotateLeft` | Relink the pointers (including `parent`) | O(1) |
| `fixInsert` | Cases 1, 2 and 3 (and their mirrors); at most 2 rotations | O(log n) |
| `fixRemove` | Cases 1, 2, 3 and 4 (and their mirrors); at most 3 rotations | O(log n) |
| `isValid` | Checks the five properties and the BST ordering (useful for tests) | O(n) |
| `print(IN_ORDER / PRE_ORDER / POST_ORDER)` | Depth-first recursion (DFS), each item followed by its color, like `20(B)` | O(n) |
| `print(LEVEL_ORDER)` | Breadth-first (BFS) with a `LinkedQueue`, one level per line | O(n) |
| `print(DRAW)` | Recursive drawing with `├──` and `└──`, each item followed by its color | O(n) |
| `size`, `isEmpty` | Counter updated on every `insert` and `remove` | O(1) |
| `height` | Computed recursively, because nodes do not store it | O(n) |
| `clear`, destructor | Post-order deletion | O(n) |

### Insertion fix-up (parent is the **left** child of the grandparent)

| Case | Situation | Fix |
|---|---|---|
| **1** | Uncle is RED | Parent and uncle become BLACK, grandparent becomes RED, and the problem moves up to the grandparent. |
| **2** | Uncle is BLACK and `node` is a **right** child (Left-Right) | `rotateLeft(parent)`, which turns it into Case 3. |
| **3** | Uncle is BLACK and `node` is a **left** child (Left-Left) | Parent becomes BLACK, grandparent becomes RED, `rotateRight(grandparent)`. |

### Removal fix-up (`x` is the **left** child of `parent`, and carries an "extra black")

| Case | Situation | Fix |
|---|---|---|
| **1** | Sibling is RED | Recolor and `rotateLeft(parent)`, so that the sibling becomes BLACK (continues in 2, 3 or 4). |
| **2** | Sibling is BLACK and both nephews are BLACK | Sibling becomes RED and the extra black moves up to the parent. |
| **3** | Sibling is BLACK, far nephew is BLACK, near nephew is RED | Recolor and `rotateRight(sibling)`, which turns it into Case 4. |
| **4** | Sibling is BLACK and the far nephew is RED | Sibling takes the parent's color, parent and far nephew become BLACK, `rotateLeft(parent)`. **Done.** |

Naming used in the code: `node`, `parent`, `grandparent` and `uncle` for the insertion; `x`, `parent`, `sibling` and near/far nephew for the removal.

<details>
<summary><strong>Examples for each operation</strong></summary>

### 1. Insertion with Recoloring (Case 1 happens later)
```
insert: 10 20 30 15

after 10:   10(B)
after 20:   10(B)
            └── 20(R)
after 30:   20(B)                 (RR rotation: Case 3 mirror)
            ├── 10(R)
            └── 30(R)
after 15:   20(B)                 (RED uncle: recolor)
            ├── 10(B)
            │   └── 15(R)
            └── 30(B)

size = 4, height = 2, isValid() = true
```

### 2. The Four Rotations on Insertion (BLACK uncle)
```
Insertion order   Case
30 20 10          Left-Left   (Case 3)
10 20 30          Right-Right (Case 3 mirror)
30 10 20          Left-Right  (Case 2, then Case 3)
10 30 20          Right-Left  (Case 2 mirror, then Case 3 mirror)

In all four cases the result is the same:  PRE_ORDER 20(B) 10(R) 30(R)
```

### 3. Fix-up Log on Insertion (`setShowCases(true)`)
```
insert 20 10 30 5:
  [Insert Case 1] node 5: RED uncle (30) -> parent 10 and uncle turn BLACK, grandparent 20 turns RED

insert 30 10 20:
  [Insert Case 2] node 20: BLACK uncle, Left-Right -> LEFT rotation on parent 10
  [Insert Case 3] node 10: BLACK uncle, Left-Left -> RIGHT rotation on grandparent 30 (parent turns BLACK, grandparent RED)

insert 30 20 10:
  [Insert Case 3] node 10: BLACK uncle, Left-Left -> RIGHT rotation on grandparent 30 (parent turns BLACK, grandparent RED)
```

### 4. Sequential Insertions
```
insert 1 2 3 4 5 6 7

2(B)
├── 1(B)
└── 4(R)
    ├── 3(B)
    └── 6(B)
        ├── 5(R)
        └── 7(R)

height = 3  (a BST would have height 6)

insert 1 ... 100:  height = 10, limit 2·log₂(101) = 13.3
```

### 5. Traversals
```
insert: 30 20 40 10 25 35 50

IN_ORDER:    10(R) 20(B) 25(R) 30(B) 35(R) 40(B) 50(R)
PRE_ORDER:   30(B) 20(B) 10(R) 25(R) 40(B) 35(R) 50(R)
POST_ORDER:  10(R) 25(R) 20(B) 35(R) 50(R) 40(B) 30(B)
LEVEL_ORDER: 30(B)
             20(B) 40(B)
             10(R) 25(R) 35(R) 50(R)
```

### 6. Removal: RED Leaf and Case 2
```
insert: 20 10 30 5        PRE_ORDER 20(B) 10(B) 5(R) 30(B)

remove(5)    RED leaf: nothing to fix       ->  20(B) 10(B) 30(B)
remove(10)   BLACK leaf, BLACK sibling and
             BLACK nephews (Case 2)         ->  20(B) 30(R)
```
Removing a RED node never breaks a property. Removing a BLACK node leaves an "extra black" to be fixed.

### 7. Removal: Cases 1, 3 and 4
```
Case 4 (far nephew RED)
insert 20 10 30 40         PRE_ORDER 20(B) 10(B) 30(B) 40(R)
remove(10)                 [Remove Case 4] far nephew 40 is RED -> LEFT rotation on parent 20, done
                           PRE_ORDER 30(B) 20(B) 40(B)

Case 3, then Case 4 (near nephew RED)
insert 20 10 30 25         PRE_ORDER 20(B) 10(B) 30(B) 25(R)
remove(10)                 [Remove Case 3] far nephew is BLACK, near nephew 25 is RED -> RIGHT rotation on sibling 30
                           [Remove Case 4] far nephew 30 is RED -> LEFT rotation on parent 20, done
                           PRE_ORDER 25(B) 20(B) 30(B)

Case 1, then Case 2 (RED sibling)
insert 1 ... 7, remove(1)  [Remove Case 1] RED sibling 4 -> recolor and LEFT rotation on parent 2
                           [Remove Case 2] BLACK sibling 3 with BLACK nephews -> sibling turns RED, extra black moves up to 2
                           4(B)
                           ├── 2(B)
                           │   └── 3(R)
                           └── 6(B)
                               ├── 5(R)
                               └── 7(R)
```

### 8. Removal of a Node with Two Children
```
insert 1 ... 7, remove(2)      (the root)

PRE_ORDER: 3(B) 1(B) 6(R) 4(B) 5(R) 7(B)       size = 6, isValid() = true
```
The item of the node is replaced by its **in-order successor** (here 3), and the successor node is the one that is actually removed and fixed up.

### 9. Validity under Stress
```
Insert 100 values in a scattered order, checking isValid() after every insertion  ->  always true
Remove the 100 values in a scattered order, checking isValid() after every removal ->  always true
The tree is empty at the end.
```

### 10. Search, Duplicates and Empty Tree
```
search(25)  ->  true          insert 10 three times  ->  size = 1
search(99)  ->  false         print(DRAW) on an empty tree  ->  Empty tree
```

</details>

### AVL vs. Red-Black

| | AVL | Red-Black |
|---|---|---|
| Extra data in the node | `height` | `color` and `parent` |
| Height bound | ≈ 1.44 · log₂(n + 2) | ≤ 2 · log₂(n + 1) |
| Balancing | Stricter: shorter tree, faster search | Looser: fewer rotations |
| Rotations per insertion | up to 2 | up to 2 |
| Rotations per removal | up to O(log n) | up to 3 |
| `height()` | O(1) | O(n) |

---

## 💻 How to Run

Compile the test suite from the **root** of the repository:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude -o rb-test src/RedBlackTreeTest.cpp
./rb-test
```

---

## ⚠️ Design Notes

- **Interface first:** `RedBlackTree<T>` inherits from `Tree<T>`, the same interface as the BST and the AVL tree.
- **Only `operator<` is required from `T`** (plus `operator<<` for printing). Equality is derived from it. Duplicates are ignored.
- **A new node is always RED.** Inserting a RED node never breaks property 4; at most it breaks property 3 (two reds in a row), which `fixInsert` repairs.
- **Null leaves are BLACK:** `isRed(nullptr)` is `false` and `isBlack(nullptr)` is `true`. This is why Cases 2, 3 and 4 can test the nephews without checking for `nullptr` first.
- **The insertion is iterative**, not recursive, because the fix-up climbs the tree using `parent` pointers.
- **Rotations must update the `parent` pointers** and, when the rotated node was the root, update `root`. Local variables (`node`, `parent`, `sibling`...) are **not** changed by a rotation, so they must be reassigned by hand after it (for example, after Case 2 and Case 3 of the removal).
- **Only removing a BLACK node needs a fix-up.** Removing a RED node never breaks a property.
- **Removal with two children:** copy the successor's item and then remove the successor node, which has at most one child.
- **`transplant`** replaces a subtree by another one in the parent, which keeps the removal short.
- **`isValid()`** checks the five properties and the BST ordering. The stress test calls it after every operation.
- **`setShowCases(true)`** prints each fix-up case (didactic use). It belongs to `RedBlackTree` only and is not part of the `Tree` contract.
- **`insertRandom` is numeric only:** for other types it throws `std::logic_error`.
- **Copying is disabled** (`= delete`): a shallow copy would delete the same nodes twice.
- **Height uses edges:** empty tree = −1, single node = 0.

---

## ✅ Requirements

- C++17 compiler or newer (GCC, Clang, or MSVC)
- CMake ≥ 3.20
- CLion (recommended) or any IDE/editor of your choice

---

## 📚 Reference

Class material: *Red-Black Trees* (Data Structures II, Professor Júnio Moreira).

<br>

<p align="right">
  <a href="#-ed2--red-black-trees">🇺🇸 English</a> ·
  <a href="#-ed2--árvores-rubro-negras">🇧🇷 Português</a>
</p>

<br>

<details>
<summary><strong>🇧🇷 Clique para ver a versão em Português</strong></summary>

# 📘 ED2 — Árvores Rubro-Negras

Projeto de fixação para **Estrutura de Dados II** — uma Árvore Rubro-Negra autobalanceada em C++ construída sobre a interface abstrata `Tree<T>` (cores dos nós, ponteiros para o pai, o ajuste da inserção com os Casos 1, 2 e 3, o ajuste da remoção com os Casos 1 a 4, percursos, desenho da árvore com as cores, um verificador de validade e um registro opcional dos casos de ajuste).

> Instituto Federal de Educação, Ciência e Tecnologia do Triângulo Mineiro — Campus Patrocínio
> Curso: Tecnologia em Análise e Desenvolvimento de Sistemas — 4º Período — Noturno
> Unidade Curricular: Estrutura de Dados II
> Professor: Júnio Moreira

---

## 📁 Estrutura do Projeto

```
ed2-red-black-tree-cpp/
├── cmake-build-debug/
├── include/
│   ├── LinkedQueue.h
│   ├── Queue.h
│   ├── RedBlackTree.h
│   └── Tree.h
├── src/
│   └── RedBlackTreeTest.cpp
├── .gitignore
├── CMakeLists.txt
├── main.cpp
├── README.md
├── External Libraries/
└── Scratches and Consoles/
```

A árvore fica em `include/` e é **apenas de cabeçalhos** (templates). A suíte de testes está em `src/RedBlackTreeTest.cpp` e segue o mesmo padrão dos outros projetos: cada teste imprime o valor `Expected` ao lado do valor real.

| Arquivo | Responsabilidade |
|---|---|
| `Tree.h` | Interface abstrata pura `Tree<T>` e o enum `PrintStrategy`. Compartilhada com a ABB e a AVL. |
| `RedBlackTree.h` | `RedBlackTree<T>`: `struct Node` (item, left, right, **parent**, **color**), auxiliares de cor, `transplant`, as rotações, `fixInsert`, `fixRemove`, `isValid` e a API pública. |
| `Queue.h` / `LinkedQueue.h` | Fila usada no percurso em largura (por níveis). |
| `RedBlackTreeTest.cpp` | Testes de inserção, dos casos de ajuste, remoção, balanceamento, um teste de estresse com verificação de validade, duplicatas, `insertRandom`, `clear` e itens `std::string`. |

> **Sobre o `Node`:** em comparação com o nó da AVL, ele guarda uma **cor** e um **ponteiro para o pai** no lugar da altura. Um nó novo sempre começa **VERMELHO**, o que nunca quebra a propriedade da altura-negra.

---

## 📝 As Cinco Propriedades

| # | Propriedade |
|---|---|
| 1 | Todo nó é VERMELHO ou PRETO. |
| 2 | A raiz é PRETA. |
| 3 | Um nó VERMELHO nunca tem filho VERMELHO (sem dois vermelhos seguidos). |
| 4 | Todo caminho de um nó até as folhas nulas tem o **mesmo número de nós PRETOS** (a altura-negra). |
| 5 | As folhas nulas (`nullptr`) são consideradas PRETAS. |

Juntas, elas garantem que a altura nunca passa de `2 · log₂(n + 1)`.

---

## 📝 Operações

`n` é o número de nós. Graças às propriedades, a altura é sempre O(log n).

| Operação | Técnica | Complexidade |
|---|---|---|
| `insert` | Inserção iterativa de ABB de uma folha VERMELHA e depois `fixInsert` subindo pelos ponteiros para o pai; duplicatas são ignoradas | O(log n) |
| `search` | Igual à ABB, sobre uma árvore sempre balanceada | O(log n) |
| `remove` | Remoção de ABB (sucessor com dois filhos) e depois `fixRemove` apenas se um nó PRETO foi removido | O(log n) |
| `rotateRight` / `rotateLeft` | Religar os ponteiros (inclusive `parent`) | O(1) |
| `fixInsert` | Casos 1, 2 e 3 (e os espelhos); no máximo 2 rotações | O(log n) |
| `fixRemove` | Casos 1, 2, 3 e 4 (e os espelhos); no máximo 3 rotações | O(log n) |
| `isValid` | Verifica as cinco propriedades e a ordenação da ABB (útil em testes) | O(n) |
| `print(IN_ORDER / PRE_ORDER / POST_ORDER)` | Recursão em profundidade (DFS), cada item seguido da sua cor, como `20(B)` | O(n) |
| `print(LEVEL_ORDER)` | Largura (BFS) com uma `LinkedQueue`, um nível por linha | O(n) |
| `print(DRAW)` | Desenho recursivo com `├──` e `└──`, cada item seguido da sua cor | O(n) |
| `size`, `isEmpty` | Contador atualizado em todo `insert` e `remove` | O(1) |
| `height` | Calculada recursivamente, pois os nós não a guardam | O(n) |
| `clear`, destrutor | Remoção em pós-ordem | O(n) |

### Ajuste da inserção (o pai é filho **esquerdo** do avô)

| Caso | Situação | Correção |
|---|---|---|
| **1** | O tio é VERMELHO | Pai e tio ficam PRETOS, o avô fica VERMELHO e o problema sobe para o avô. |
| **2** | O tio é PRETO e `node` é filho **direito** (Esquerda-Direita) | `rotateLeft(parent)`, o que leva ao Caso 3. |
| **3** | O tio é PRETO e `node` é filho **esquerdo** (Esquerda-Esquerda) | O pai fica PRETO, o avô fica VERMELHO, `rotateRight(grandparent)`. |

### Ajuste da remoção (`x` é o filho **esquerdo** de `parent` e carrega um "preto extra")

| Caso | Situação | Correção |
|---|---|---|
| **1** | O irmão é VERMELHO | Recolore e `rotateLeft(parent)`, para que o irmão fique PRETO (segue para 2, 3 ou 4). |
| **2** | O irmão é PRETO e os dois sobrinhos são PRETOS | O irmão fica VERMELHO e o preto extra sobe para o pai. |
| **3** | O irmão é PRETO, o sobrinho distante é PRETO e o sobrinho próximo é VERMELHO | Recolore e `rotateRight(sibling)`, o que leva ao Caso 4. |
| **4** | O irmão é PRETO e o sobrinho distante é VERMELHO | O irmão assume a cor do pai, pai e sobrinho distante ficam PRETOS, `rotateLeft(parent)`. **Fim.** |

Nomes usados no código: `node`, `parent`, `grandparent` e `uncle` na inserção; `x`, `parent`, `sibling` e sobrinho próximo/distante na remoção.

<details>
<summary><strong>Exemplos de cada operação</strong></summary>

### 1. Inserção com Recoloração (o Caso 1 aparece depois)
```
insert: 10 20 30 15

após 10:    10(B)
após 20:    10(B)
            └── 20(R)
após 30:    20(B)                 (rotação Direita-Direita: espelho do Caso 3)
            ├── 10(R)
            └── 30(R)
após 15:    20(B)                 (tio VERMELHO: recoloração)
            ├── 10(B)
            │   └── 15(R)
            └── 30(B)

size = 4, height = 2, isValid() = true
```

### 2. As Quatro Rotações na Inserção (tio PRETO)
```
Ordem de inserção   Caso
30 20 10            Esquerda-Esquerda (Caso 3)
10 20 30            Direita-Direita   (espelho do Caso 3)
30 10 20            Esquerda-Direita  (Caso 2 e depois Caso 3)
10 30 20            Direita-Esquerda  (espelho do Caso 2 e depois espelho do Caso 3)

Nos quatro casos o resultado é o mesmo:  PRE_ORDER 20(B) 10(R) 30(R)
```

### 3. Registro dos Ajustes na Inserção (`setShowCases(true)`)
```
insert 20 10 30 5:
  [Insert Case 1] node 5: RED uncle (30) -> parent 10 and uncle turn BLACK, grandparent 20 turns RED

insert 30 10 20:
  [Insert Case 2] node 20: BLACK uncle, Left-Right -> LEFT rotation on parent 10
  [Insert Case 3] node 10: BLACK uncle, Left-Left -> RIGHT rotation on grandparent 30 (parent turns BLACK, grandparent RED)

insert 30 20 10:
  [Insert Case 3] node 10: BLACK uncle, Left-Left -> RIGHT rotation on grandparent 30 (parent turns BLACK, grandparent RED)
```

### 4. Inserções Sequenciais
```
insert 1 2 3 4 5 6 7

2(B)
├── 1(B)
└── 4(R)
    ├── 3(B)
    └── 6(B)
        ├── 5(R)
        └── 7(R)

height = 3  (uma ABB teria altura 6)

insert 1 ... 100:  height = 10, limite 2·log₂(101) = 13,3
```

### 5. Percursos
```
insert: 30 20 40 10 25 35 50

IN_ORDER:    10(R) 20(B) 25(R) 30(B) 35(R) 40(B) 50(R)
PRE_ORDER:   30(B) 20(B) 10(R) 25(R) 40(B) 35(R) 50(R)
POST_ORDER:  10(R) 25(R) 20(B) 35(R) 50(R) 40(B) 30(B)
LEVEL_ORDER: 30(B)
             20(B) 40(B)
             10(R) 25(R) 35(R) 50(R)
```

### 6. Remoção: Folha VERMELHA e Caso 2
```
insert: 20 10 30 5        PRE_ORDER 20(B) 10(B) 5(R) 30(B)

remove(5)    folha VERMELHA: nada a corrigir   ->  20(B) 10(B) 30(B)
remove(10)   folha PRETA, irmão PRETO e
             sobrinhos PRETOS (Caso 2)         ->  20(B) 30(R)
```
Remover um nó VERMELHO nunca quebra uma propriedade. Remover um nó PRETO deixa um "preto extra" a ser corrigido.

### 7. Remoção: Casos 1, 3 e 4
```
Caso 4 (sobrinho distante VERMELHO)
insert 20 10 30 40         PRE_ORDER 20(B) 10(B) 30(B) 40(R)
remove(10)                 [Remove Case 4] far nephew 40 is RED -> LEFT rotation on parent 20, done
                           PRE_ORDER 30(B) 20(B) 40(B)

Caso 3 e depois Caso 4 (sobrinho próximo VERMELHO)
insert 20 10 30 25         PRE_ORDER 20(B) 10(B) 30(B) 25(R)
remove(10)                 [Remove Case 3] far nephew is BLACK, near nephew 25 is RED -> RIGHT rotation on sibling 30
                           [Remove Case 4] far nephew 30 is RED -> LEFT rotation on parent 20, done
                           PRE_ORDER 25(B) 20(B) 30(B)

Caso 1 e depois Caso 2 (irmão VERMELHO)
insert 1 ... 7, remove(1)  [Remove Case 1] RED sibling 4 -> recolor and LEFT rotation on parent 2
                           [Remove Case 2] BLACK sibling 3 with BLACK nephews -> sibling turns RED, extra black moves up to 2
                           4(B)
                           ├── 2(B)
                           │   └── 3(R)
                           └── 6(B)
                               ├── 5(R)
                               └── 7(R)
```

### 8. Remoção de um Nó com Dois Filhos
```
insert 1 ... 7, remove(2)      (a raiz)

PRE_ORDER: 3(B) 1(B) 6(R) 4(B) 5(R) 7(B)       size = 6, isValid() = true
```
O item do nó é substituído pelo seu **sucessor em-ordem** (aqui 3), e o nó sucessor é o que realmente é removido e corrigido.

### 9. Validade sob Estresse
```
Inserir 100 valores em ordem espalhada, verificando isValid() após cada inserção  ->  sempre true
Remover os 100 valores em ordem espalhada, verificando isValid() após cada remoção ->  sempre true
A árvore termina vazia.
```

### 10. Busca, Duplicatas e Árvore Vazia
```
search(25)  ->  true          insert 10 três vezes  ->  size = 1
search(99)  ->  false         print(DRAW) em árvore vazia  ->  Empty tree
```

</details>

### AVL vs. Rubro-Negra

| | AVL | Rubro-Negra |
|---|---|---|
| Dado extra no nó | `height` | `color` e `parent` |
| Limite de altura | ≈ 1,44 · log₂(n + 2) | ≤ 2 · log₂(n + 1) |
| Balanceamento | Mais rígido: árvore mais baixa, busca mais rápida | Mais frouxo: menos rotações |
| Rotações por inserção | até 2 | até 2 |
| Rotações por remoção | até O(log n) | até 3 |
| `height()` | O(1) | O(n) |

---

## 💻 Como Executar

Compile a suíte de testes a partir da **raiz** do repositório:

```bash
g++ -std=c++17 -Wall -Wextra -Iinclude -o rb-test src/RedBlackTreeTest.cpp
./rb-test
```

---

## ⚠️ Notas de Projeto

- **Interface primeiro:** `RedBlackTree<T>` herda de `Tree<T>`, a mesma interface da ABB e da AVL.
- **Só o `operator<` é exigido de `T`** (mais o `operator<<` para imprimir). A igualdade é derivada dele. Duplicatas são ignoradas.
- **Um nó novo é sempre VERMELHO.** Inserir um nó VERMELHO nunca quebra a propriedade 4; no máximo quebra a propriedade 3 (dois vermelhos seguidos), que o `fixInsert` corrige.
- **As folhas nulas são PRETAS:** `isRed(nullptr)` é `false` e `isBlack(nullptr)` é `true`. Por isso os Casos 2, 3 e 4 podem testar os sobrinhos sem verificar `nullptr` antes.
- **A inserção é iterativa**, e não recursiva, porque o ajuste sobe pela árvore usando os ponteiros `parent`.
- **As rotações precisam atualizar os ponteiros `parent`** e, quando o nó rotacionado era a raiz, atualizar `root`. As variáveis locais (`node`, `parent`, `sibling`...) **não** mudam com a rotação, então precisam ser reatribuídas à mão depois dela (por exemplo, após os Casos 2 e 3 da remoção).
- **Só a remoção de um nó PRETO precisa de ajuste.** Remover um nó VERMELHO nunca quebra uma propriedade.
- **Remoção com dois filhos:** copie o item do sucessor e depois remova o nó sucessor, que tem no máximo um filho.
- **`transplant`** troca uma subárvore por outra no pai, o que mantém a remoção curta.
- **`isValid()`** verifica as cinco propriedades e a ordenação da ABB. O teste de estresse o chama após cada operação.
- **`setShowCases(true)`** imprime cada caso de ajuste (uso didático). Ele pertence só à `RedBlackTree` e não faz parte do contrato `Tree`.
- **`insertRandom` é só numérico:** para outros tipos ele lança `std::logic_error`.
- **A cópia é desabilitada** (`= delete`): uma cópia rasa liberaria os mesmos nós duas vezes.
- **A altura é contada em arestas:** árvore vazia = −1, um único nó = 0.

---

## ✅ Requisitos

- Compilador C++17 ou mais recente (GCC, Clang ou MSVC)
- CMake ≥ 3.20
- CLion (recomendado) ou qualquer IDE/editor de sua preferência

---

## 📚 Referência

Material de aula: *Árvores Rubro-Negras* (Estrutura de Dados II, Professor Júnio Moreira).

</details>
