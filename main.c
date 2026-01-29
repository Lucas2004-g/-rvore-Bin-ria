#include <stdio.h>
#include <stdlib.h>

//estrutura basica de uma arvore binária
typedef struct no{
    int valor;
    struct no *esq;
    struct no *dir;
}No;

//função básica que cria os nós da árvore
No* criaNo(int valor){
    No* novo = (No*) malloc(sizeof(No));
    novo->valor = valor;
    novo->dir = NULL;
    novo->esq = NULL;
    return novo;
}
//estrutura para inserir de acordo com os valores que virão depois da raiz
No* insere(No* raiz , int valor){
    if (raiz == NULL)
    return criaNo(valor);
    //se o valor recebido for menor que o valor da raiz, ele vai ser inserido na parte esquerda da arvore
    if (valor < raiz->valor){
        raiz->esq  = insere(raiz->esq, valor);
    }
    //se ele for maior que a raiz, ele vai ser inserido no lado direito da árvore, tal qual uma arvore binaria é feita
        else{
            raiz->dir = insere(raiz->dir, valor);
     } 
     return raiz;
}
//vai buscar o valor que for inserido na main

No* busca(No* raiz, int valor){
    //se for nulo ou igual o valor que for inserido manualmente ele vai enviar a propria raiz
    if(raiz == NULL || raiz->valor == valor){
        return raiz;
    }
    if (valor < raiz->valor)
        return busca(raiz->esq, valor);
    else 
        return busca(raiz->dir, valor);

}

//implementação dos percursos
void emOrdem(No *raiz){
    //se a raiz for nula, nao executa
    if (raiz!= NULL){
        //ele segue pra esquerda
        emOrdem(raiz->esq);
        printf ("%d , ", raiz->valor);
        //e ele segue pra direita, a recursão vai empilhar toda essa arvore e imprimir ela basicamente
        //ao contrário, então basicamente esse procedimento serve pra impressão da arvore
        emOrdem(raiz->dir);
    }
}

void preOrdem(No *raiz){
    if (raiz!= NULL){
        printf("%d, ", raiz->valor);
        preOrdem(raiz->esq);
        preOrdem(raiz->dir);
    }
}

void posOrdem(No* raiz){
    if(raiz!=NULL){
        posOrdem(raiz->esq);
        posOrdem(raiz->dir);
        printf("%d, ", raiz->valor);
    }
}
// função pra calcular a altura de uma arvore
int altura(No* raiz){
    if (raiz == NULL){
        return 0;
    }
    int altEsq = altura (raiz->esq);
    int altDir = altura (raiz->dir);
    //(+1 pra contar o nó raiz)     
    //se a altura esquerda for maior que a direita (?) retorna a altura da esquerda ((:) se não), altura direita
    return 1 + (altEsq > altDir ? altEsq : altDir);
}

int balanceada( No* raiz){
    if (raiz == NULL){
        return 1;
    }
    //crio duas variaveis auxiliaxres
    int altEsq = altura (raiz->esq);
    int altDir = altura (raiz->dir);
    //faço a conta do valor absoluto da arvore
    //se for maior que um ela NÃO ta balanceada
    if (abs(altEsq - altDir) > 1){
        return 0;
    }
    //se nao for maior ela retorna a arvore inteia, e isso tem que valer pelos filhos também
    return balanceada(raiz->esq) && balanceada(raiz->dir);
}

int menorValor(No* raiz){
    if (raiz == NULL){
        return 0;
    }
   if (raiz->esq == NULL){
    return raiz->valor;
   }
   return menorValor(raiz->esq);
}

int maiorValor(No* raiz){
    if (raiz == NULL){
        return 0;
    }
   if (raiz->dir == NULL){
    return raiz->valor;
   }
   return maiorValor(raiz->dir);
}
int calculaSoma (No *raiz){
    if (raiz == NULL){
            return 0;
    }
    return raiz->valor + calculaSoma(raiz->esq) + calculaSoma(raiz->dir);
}   
No* remover(No *raiz, int valor){
    // se a raiz nao tiver elementos 
    if (raiz == NULL)
        return NULL;
    //se o valor estiver na subarvore a esquerda da arvore
    if (valor < raiz->valor){
        raiz->esq = remover(raiz->esq, valor);
    }
    //se o valor estiver na subarvore a direita da arvore
    else if (valor > raiz->valor){
        raiz->dir = remover(raiz->dir, valor);
    }
    else{
        //no sem filhos
        if(raiz->esq == NULL && raiz->dir == NULL){
            free(raiz);
            return NULL;
        }
        //no com um filho
        //se ele nao tiver filhos a esquerda
        else if(raiz->esq == NULL){
            No *temp = raiz->dir;
            free(raiz);
            return temp;
        }
        //se ele nao tiver filhos a direita
        else if(raiz->dir == NULL){
            No *temp = raiz->esq;
            free(raiz);
            return temp;
        }
        //aqui o temp vai receber a subarvore da esquerda
        No *temp = raiz->esq;
        //aqui ele vai descer a subarvore esquerda pra achar o maior entre ela
        while (temp->dir != NULL){
            temp = temp->dir;
        }
        //aqui ele pega esse valor e copia ele 
        raiz->valor = temp->valor;
        //ele remove esse valor copiado e coloca ele como a nova raiz da arvore
        raiz->esq = remover(raiz->esq, temp->valor);
    }
    //e retorna a arvore toda bonitinha
    return raiz;
}




int main(){
    
    No *raiz = NULL;

    raiz = insere(raiz, 10);
    raiz = insere(raiz, 100);
    raiz = insere(raiz , 2);
    raiz = insere (raiz, 33);
    raiz = insere (raiz, 35);
    raiz = insere (raiz, 44);
    raiz = insere(raiz, 12);
    raiz = insere(raiz, 1);
    raiz = insere (raiz, 3);
    raiz = insere (raiz, 22);
    raiz = insere (raiz, 50);
    raiz = insere (raiz, 5);
    raiz = insere (raiz, 2);
    raiz = insere (raiz, 1);
    raiz = insere (raiz, 3);


    balanceada(raiz);
    //menorValor(raiz);
    //maiorValor(raiz);

    
    if (balanceada(raiz)){
        printf("A arvore esta balanceada!\n");
    }else{
        printf("A arvore nao esta balanceada\n");
    }
    printf("Menor = %d\n", menorValor(raiz));
    printf("Maior = %d\n", maiorValor(raiz));

    // raiz = busca(raiz, 1);

    //raiz->esquerda->direita
    //preOrdem(raiz);
    //printf("\n");
    //esquerda->direita->raiz
    //posOrdem(raiz);
   // printf("\n");
    //esquerda->raiz->direita
   /*
    printf ("\n");
    preOrdem(raiz);
    printf ("\n");
    raiz = remover(raiz, 10);
    preOrdem(raiz);
   */





    return 0;
}