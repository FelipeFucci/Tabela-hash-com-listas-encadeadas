#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAMANHO 113

typedef struct produto {
  int id;
  char nome[100];
  double preco;
  int quantidade;
  struct produto *anterior;
  struct produto *proximo;
} produto;

produto *tabelaHash[TAMANHO];

int funcaoHash(int id) { return id % TAMANHO; }

produto *criar_novo_no(int id, char nome[], double preco, int quantidade) {
  produto *novo_no = (produto *)malloc(sizeof(produto));
  if (!novo_no) {
    printf("\nNão foi possível inserir o ID %d!\n", id);
    exit(1);
  }
  novo_no->id = id;
  strcpy(novo_no->nome, nome);
  novo_no->preco = preco;
  novo_no->quantidade = quantidade;
  novo_no->anterior = NULL;
  novo_no->proximo = NULL;

  return novo_no;
}

void inserir(int id, char nome[], double preco, int quantidade) {
  int posicao = funcaoHash(id);
  produto *novo_no = criar_novo_no(id, nome, preco, quantidade);
  if (tabelaHash[posicao] == NULL) {
    tabelaHash[posicao] = novo_no;
  } else {
    tabelaHash[posicao]->anterior = novo_no;
    novo_no->proximo = tabelaHash[posicao];
    tabelaHash[posicao] = novo_no;
  }
}

void buscar(int id) {
  int posicao = funcaoHash(id);
  produto *atual = tabelaHash[posicao];
  while (atual != NULL) {
    if (atual->id == id) {
      printf("\nO ID %d foi encontrado!\n\n", id);
      return;
    }
    atual = atual->proximo;
  }
  printf("\nO ID %d não foi encontrado!\n\n", id);
}

void remover(int id) {
  int posicao = funcaoHash(id);
  produto *atual = tabelaHash[posicao];

  while (atual != NULL) {
    if (atual->id == id) {
      if (atual->anterior != NULL) {
        atual->anterior->proximo = atual->proximo;
      } else {
        tabelaHash[posicao] = atual->proximo;
      }

      if (atual->proximo != NULL) {
        atual->proximo->anterior = atual->anterior;
      }

      free(atual);
      printf("\nO ID %d foi removido!\n\n", id);
      return;
    }
    atual = atual->proximo;
  }
  printf("\n\nO ID %d não foi encontrado!\n\n", id);
}

void imprimir() {
  for (int posicao = 0; posicao < TAMANHO; posicao++) {
    produto *atual = tabelaHash[posicao];
    while (atual != NULL) {
      printf(
          " Posição: %d| ID: %d | Nome: %s | Preço: %.2lf | Quantidade: %d\n",
          posicao, atual->id, atual->nome, atual->preco, atual->quantidade);
      atual = atual->proximo;
    }
  }
}

void liberar() {
  for (int posicao = 0; posicao < TAMANHO; posicao++) {
    produto *atual = tabelaHash[posicao];
    while (atual != NULL) {
      produto *temp = atual;
      atual = atual->proximo;
      free(temp);
    }
    tabelaHash[posicao] = NULL;
  }
  printf("\nTabela liberada da memória!\n\n");
}

void inicializar() {
  for (int posicao = 0; posicao < TAMANHO; posicao++) {
    tabelaHash[posicao] = NULL;
  }
}

int main() {
  inicializar();

  inserir(234, "Maçã", 4.99, 40);
  inserir(402, "Banana", 6.47, 70);
  inserir(797, "Laranja", 2.21, 100);
  inserir(544, "Tangerina", 3.66, 200);

  remover(234);
  buscar(234);

  imprimir();
  liberar();

  return 0;
}
