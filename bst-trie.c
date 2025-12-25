#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// ========== BST : Árvore de Busca Binária ==========

// Estrutura do nó da BST
// [PONTO DE ATENÇÃO #1]Definição das estruturas(BST e Trie)
typedef struct NoBST {
    char valor[50];
    struct NoBST *esquerda; // Ponteiro para o filho da esquerda
    struct NoBST *direita;  // Ponteiro para o filho da direita
} NoBST;

// Cria um novo nó da BST
// [PONTO DE ATENÇÃO #2]Função de criação de nós e fnções básicas para cada estrutura
NoBST* criarNoBST(const char* valor) {
    NoBST* novo = (NoBST *)malloc(sizeof(NoBST)); // [PONTEIROS] malloc retorna o endereço do nó criado, que sera manipulado via ponteiro.
    strcpy(novo->valor, valor); 
    novo->esquerda = NULL;  // [PONTEIROS] Um ponteiro nulo indica "não tem filho (folha)."
    novo->direita = NULL;  // [PONTEIROS] Um ponteiro nulo indica "não tem filho (folha)."
    return novo;           //[PONTEIROS] Retorna o endereço do nó criado.
}

// Insere elemento na BST (ordem alfabética)
NoBST* inserirBST(NoBST* raiz, const char* valor) {
    if (raiz == NULL) 
        return criarNoBST(valor);
    if (strcmp(valor, raiz->valor) < 0) 
        raiz->esquerda = inserirBST(raiz->esquerda, valor); // [PONTEIROS] Liga o campo "esquerda" para apontar para o novo nó inserido.
    else
        raiz->direita = inserirBST(raiz->direita, valor); // [PONTEIROS] Liga o campo "direita" para apontar para o novo nó inserido.
    return raiz; // [PONTEIROS] Sempre devolve o ponteiro (endereço) da raiz da árvore atualizad.
}

// Busca elemento na BST
bool buscarBST(NoBST* raiz, const char* chave) {
    if (raiz == NULL) 
        return false;
    if (strcmp(chave, raiz->valor) == 0) 
        return true;
    if (strcmp(chave, raiz->valor) < 0) 
        return buscarBST(raiz->esquerda, chave); // [PONTEIROS] Vai seguindo o ponteiro  para esquerda.
    else
        return buscarBST(raiz->direita, chave); // [PONTEIROS] Vai seguindo o ponteiro para direita.
}

// Percurso em ordem (ordem alfabetica)
// Visita a subarvore esquerda, o no atual e depois a direita. Exibe valores em ordem alfabetica (ou numerica)
void emOrdemBST(NoBST* raiz) {
    if (raiz != NULL) {
        emOrdemBST(raiz->esquerda); // [PONTEIROS] Percorre a subárvore esquerda.
        printf("%s ", raiz->valor);
        emOrdemBST(raiz->direita); // [PONTEIROS] Percorre a subárvore direita.  
    }
}

// Libera a memória da BST
void liberarBST(NoBST* raiz) {
    if (raiz != NULL) {
        liberarBST(raiz->esquerda); // [PONTEIROS] Libera toda a subárvore esquerda.
        liberarBST(raiz->direita);  // [PONTEIROS] Libera toda a subárvore direita.
        free(raiz);                 // [PONTEIROS] Libera o nó atual.
    }
}


// ========== Trie: Árvore de Prefixos para Strings ==========

#define TAMANHO_ALFABETO 26

// Estrutura do nó da Trie
// [PONTO DE ATENÇÃO #1]Definição das estruturas(BST e Trie)
typedef struct NoTrie {
    struct NoTrie* filhos[TAMANHO_ALFABETO]; // Ponteiros para os filhos
    bool ehfimDePalavra;                        // Indica se é o fim de uma palavra
} NoTrie;

// Cria um novo nó da Trie
// [PONTO DE ATENÇÃO #2]Função de criação de nós e fnções básicas para cada estrutura
NoTrie* criarNoTrie() {
    NoTrie* novo = (NoTrie *)malloc(sizeof(NoTrie)); // [PONTEIROS] malloc retorna o endereço do nó criado, que sera manipulado via ponteiro.
    novo->ehfimDePalavra = false;
    for (int i = 0; i < TAMANHO_ALFABETO; i++) {
        novo->filhos[i] = NULL; // [PONTEIROS] Inicializa todos os ponteiros dos filhos como NULL.
    }
    return novo; // [PONTEIROS] Retorna o endereço do nó criado.
}

// Normaliza string (minusculas e sem acentos) - Função auxiliar
// [PONTO DE ATENÇÃO #4]nORMALZIACAO PADroniza a palavra antes de inserir / buscar na trie
void normalizar(const char* entrada, char* saida) {
    int j = 0;
    for (int i = 0; entrada[i] != '\0'; i++) {
        char c = entrada[i];
        if (c >= 'A' && c <= 'Z') c += 32; // Converte para minúscula
        if (c >= 'a' && c <= 'z') saida[j++] = c; // Apenas letras
    }
    saida[j] = '\0'; // Termina a string
}

// Insere palavra na Trie
void inserirTrie(NoTrie* raiz, const char* palavra) {
    NoTrie* atual = raiz;
    for (int i = 0; palavra[i] != '\0'; i++) {
        int indice = palavra[i] - 'a'; // Calcula o índice do caractere
        if (atual->filhos[indice] == NULL)
            atual->filhos[indice] = criarNoTrie(); // [PONTEIROS] Cria um novo nó se não existir.
            atual = atual->filhos[indice]; // [PONTEIROS] Move para o próximo nó.
        }
        atual->ehfimDePalavra = true; // Marca o fim da palavra
}

// Busca palavra na Trie
bool buscarTrie(NoTrie* raiz, const char* palavra) {
    NoTrie* atual = raiz;
    for (int i = 0; palavra[i] != '\0'; i++) {
        int indice = palavra[i] - 'a'; // Calcula o índice do caractere
        if (atual->filhos[indice] == NULL)
            return false; // Palavra não encontrada
        atual = atual->filhos[indice]; // [PONTEIROS] Move para o próximo nó.
    }
    return atual != NULL && atual->ehfimDePalavra; // Verifica se é o fim da palavra
}

// Lista palavras na Trie (lexicograficamente)
void listarPalavras(NoTrie* no, char* buffer, int nivel) {
    if (no->ehfimDePalavra) {
        buffer[nivel] = '\0';
        printf("%s\n", buffer);
    }
    for (int i = 0; i < TAMANHO_ALFABETO; i++) {
        if (no->filhos[i] != NULL) {
            buffer[nivel] = 'a' + i;
            listarPalavras(no->filhos[i], buffer, nivel + 1); // [PONTEIROS] Chama recursivamente para o filho.
        }
    }
}

// Libera a memória da Trie
void liberarTrie(NoTrie* no) {
    for (int i = 0; i < TAMANHO_ALFABETO; i++)
        if (no->filhos[i] != NULL)
            liberarTrie(no->filhos[i]); // [PONTEIROS] Libera recursivamente os filhos.
      free(no); // [PONTEIROS] Libera o nó atual.
}


// ============== FUNÇÃO PRINCIPAL (MAIN) ==============
int main() {
// --------------------- BST ---------------------
printf("\n=== (BST) ===\n");
NoBST* raizBST = NULL;
raizBST = inserirBST(raizBST, "Pegadas de Lana");
raizBST = inserirBST(raizBST, "Chave perdida");
raizBST = inserirBST(raizBST, "Livro com pagina faltando");
raizBST = inserirBST(raizBST, "Lençol manchado");
raizBST = inserirBST(raizBST, "Gaveta perdida");

printf("Em ordem (BST): ");
emOrdemBST(raizBST);
printf("\nBusca 'Lençol manchado' na BST: %s\n", buscarBST(raizBST, "Lençol manchado") ? "Encontrado" : "Não encontrado");
printf("Busca 'Óculos quebrados' na BST: %s\n", buscarBST(raizBST, "Oculos") ? "Encontrado" : "Não encontrado");

// --------------------- Trie ---------------------
printf("\n=== (Trie) ===\n");
NoTrie* raizTrie = criarNoTrie();
char normalizada[100];

// Inserção de palavras normalizadas (minusculo, sem espaço)
normalizar("Pegadas de Lana", normalizada);
inserirTrie(raizTrie, normalizada);
normalizar("Chave perdida", normalizada);
inserirTrie(raizTrie, normalizada);
normalizar("Livro com pagina faltando", normalizada);
inserirTrie(raizTrie, normalizada);
normalizar("Lençol manchado", normalizada);
inserirTrie(raizTrie, normalizada);
normalizar("Gaveta perdida", normalizada);
inserirTrie(raizTrie, normalizada);

printf("Palavras na Trie: ");
char buffer[100];
// [PONTO DE ATENÇÃO #6] Visualização: exibe dados em ordem (BST) ou prefixo (Trie)
listarPalavras(raizTrie, buffer, 0);
printf("\n");
normalizar("Lençol manchado", normalizada);
printf("Busca 'Lençol manchado' na Trie: %s\n", buscarTrie(raizTrie, normalizada) ? "Encontrado" : "Não encontrado");
normalizar("Oculos", normalizada);
printf("Busca 'Óculos quebrados' na Trie: %s\n", buscarTrie(raizTrie, normalizada) ? "Encontrado" : "Não encontrado");


// Libera memória
// [PONTO DE ATENÇÃO #7] Liberação de memória detodas as estruturas
liberarBST(raizBST);
liberarTrie(raizTrie);

    return 0;
}