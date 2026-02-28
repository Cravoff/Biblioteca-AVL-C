#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 1000



//valores relacionados a cada usuario 
typedef struct User {
    char name[100];
    char passwordhash; // armazenar o hash da senha
} User;

//valores relacionados a cada livro para montar a arvore AVL
typedef struct Book {
    char title[100];
    int amount; //quantidade total de exemplares do livro
    int maxAmount; //quantidade máxima de exemplares do livro
    char author[100];
    struct Book* left;
    struct Book* right;
    int height;
    struct User* rentedBy[MAX]; // Ponteiro para o usuário que alugou o livro (NULL se disponível)
} Book;


//tudo minusculo para evitar entrada sensivel 
void lowercase(char* str) {
    for (int i = 0; str[i]; i++) {
        if (str[i] >= 'A' && str[i] <= 'Z') {
            str[i] = str[i] + ('a' - 'A');
        }
    }
}



char hashPassword(const char* password) {
    // Simples função de hash para a senha (não é segura, apenas para demonstração)
    char hash = 0;
    for (int i = 0; password[i]; i++) {
        hash += password[i];
    }
    return hash;
}


//função para comparar 
int compareStrings(const char* str1, const char* str2) {
    return strcmp(str1, str2);
}


//maximo 
int max(int a, int b) {
    return (a > b) ? a : b;
}


//altura da arvore
int Height(Book* node) {
    if (node == NULL)
        return 0;
    return node->height;
}


//criando no do livro 
Book *createNode(char* title, char* author, int amount) {
    Book* newNode = (Book*)malloc(sizeof(Book));
    strcpy(newNode->title, title);
    strcpy(newNode->author, author);
    newNode->amount = amount; // Disponivel
    newNode->maxAmount = amount; // Quantidade máxima
    newNode->left = NULL;
    newNode->right = NULL;
    newNode->height = 1;

    for(int i = 0; i < MAX; i++) {
        newNode->rentedBy[i] = NULL; // Inicializa os ponteiros de aluguel como NULL
    }

    return newNode;
}


//rotação para direita da arvore AVL
Book* rightRotate(Book* y) {
    Book* x = y->left;
    Book* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(Height(y->left), Height(y->right)) + 1;

    x->height = max(Height(x->left), Height(x->right)) + 1;

    return x;
}




//rotação para esquerda da arvore AVL
Book* leftRotate(Book* x) {
    Book* y = x->right;
    Book* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(Height(x->left), Height(x->right)) + 1;

    y->height = max(Height(y->left), Height(y->right)) + 1;

    return y;
}




//Balanceamento da arvore AVL
int getBalance(Book* node) {
    if (node == NULL)
        return 0;
    return Height(node->left) - Height(node->right);
}

//limpeza de memoria da arvore AVL
void freeBooks(Book* root) {
    if (root == NULL)
        return;
    freeBooks(root->left);
    freeBooks(root->right);
    for(int i = 0; i < MAX; i++) {
        if (root->rentedBy[i] != NULL) {
            free(root->rentedBy[i]);
        }
    }
    free(root);
}


//insersão de livros na arvore 
Book* insert(Book* node, char* title, char* author, int amount) {
    if (node == NULL)
        return (createNode(title, author, amount));

    if (compareStrings(title, node->title) < 0)
        node->left = insert(node->left, title, author, amount);
    else if (compareStrings(title, node->title) > 0)
        node->right = insert(node->right, title, author, amount);
    else
        return node;

    node->height = 1 + max(Height(node->left), Height(node->right));

    int balance = getBalance(node);
    
   
    if (balance > 1 && compareStrings(title, node->left->title) < 0)
        return rightRotate(node);

    if (balance < -1 && compareStrings(title, node->right->title) > 0)
        return leftRotate(node);

    if (balance > 1 && compareStrings(title, node->left->title) > 0) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && compareStrings(title, node->right->title) < 0) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}




//printar os livros antes de ordenado 
void preOrder(Book* root) {
    if (root == NULL) {
        return;
    }
    printf("%s\n", root->title);
    preOrder(root->left);
    preOrder(root->right);
    //obrigatoriamente vai demorar o tempo 1x para printar todos os livros
}


//printar os livros na ordem
void inOrder(Book* root) {
    if (root == NULL) {
        return;
    }
    inOrder(root->left);
    printf("%s\n", root->title);
    inOrder(root->right);
}



//printar os livros na ordem
void printBooks(Book* root) {
    if (root == NULL) {
        return;
    }
    printBooks(root->left);
    printf("Titulo: %s, Autor: %s, Quantidade disponinvel: %d\n", root->title, root->author, root->amount);
    printBooks(root->right);
}


//print menu
void menu_adm(){
    printf("1 - Adicionar livro\n");
    printf("2 - Remover livro\n");
    printf("3 - Buscar livro\n");
    printf("4 - Listar livros\n");
    printf("5 - Alugar livro\n");
    printf("6 - Devolver livro\n");
    printf("7 - Sair\n");
}






//função para buscar o livro na arvore 
void searchBook(Book* root, char* title) {
    if (root == NULL) {
        printf("Livro nao encontrado!\n");
        return;
    }
    if (compareStrings(title, root->title) == 0) {
        printf("Livro encontrado: %s por %s\n", root->title, root->author);
        if(root->amount) {
            printf("Status: Disponivel %d livros\n",root->amount);
        } else {
            printf("Status: Indisponivel\n");
        }
        return;
    }
    if (compareStrings(title, root->title) < 0) {
        searchBook(root->left, title);
    } else {
        searchBook(root->right, title);
    }
}

int verifyBook(Book* root, char* title) {
    if (root == NULL) {
        return 0;
    }
    if (compareStrings(title, root->title) == 0) {
        return 1; // Livro encontrado
    }
    if (compareStrings(title, root->title) < 0) {
        return verifyBook(root->left, title);
    } else {
        return verifyBook(root->right, title);
    }
}

void add_amount_Book(Book* root, char* title, int amount) {
    if (root == NULL) {
        printf("Livro nao encontrado!\n");
        return;
    }
    if (compareStrings(title, root->title) == 0) {
        root->amount += amount; // Adiciona a quantidade ao livro existente
        root->maxAmount += amount; // Atualiza a quantidade máxima
        printf("Quantidade de exemplares atualizada com sucesso!\n");
        return;
    }
    if (compareStrings(title, root->title) < 0) {
        add_amount_Book(root->left, title, amount);
    } else {
        add_amount_Book(root->right, title, amount);
    }
}

//adicionar livro e verificar se o livro já existe para evitar duplicidade
void addBook(Book** root) {
    char title[100];
    char author[100];
    int amount;
    printf("Digite o titulo do livro:");
    scanf(" %[^\n]%*c", title);
    lowercase(title); 
    printf("Digite o autor do livro:");
    scanf(" %[^\n]%*c", author);
 
    if (verifyBook(*root, title) == 1) {
        printf("Livro ja existe!\n");
        printf("Digite a quantidade de exemplares a ser adicionada: ");
        scanf("%d", &amount);
        add_amount_Book(*root, title, amount); // Se o livro já existe, apenas atualiza a quantidade
        return;
    }
    printf("Digite a quantidade de exemplares do livro:");
    scanf("%d", &amount);

    *root = insert(*root, title, author, amount);
    printf("Livro adicionado com sucesso!\n");
}




//aluguel de livro verificando a disponibilidade 
void rentBook(Book* root, char* title) {
    if (root == NULL) {
        printf("Livro nao encontrado!\n");
        return;
    }
    if (compareStrings(title, root->title) == 0) {
        if(root->amount) {
            for (int i = 0; i < MAX; i++) {
                if (root->rentedBy[i] == NULL) {
                    root->rentedBy[i] = (User*)malloc(sizeof(User)); // Aloca memória para o usuário
                    printf("Digite o nome do usuario que esta alugando o livro: ");
                    scanf(" %[^\n]%*c", root->rentedBy[i]->name);
                    printf("Digite a senha do usuario: ");
                    char password[100];
                    scanf(" %[^\n]%*c", password);
                    root->rentedBy[i]->passwordhash = hashPassword(password);
                    break;
                }
            }
            root->amount = root->amount - 1; // Decrementa a quantidade disponível
            printf("Livro alugado com sucesso!\n");
        } else {
            printf("Livro indisponivel para aluguel!\n");
        }
        return;
    }
    if (compareStrings(title, root->title) < 0) {
        rentBook(root->left, title);
    } else {
        rentBook(root->right, title);
    }
}

//função para encontrar o nó com o menor valor (usado na remoção)
Book* minValueNode(Book* root) {
    Book* current = root;
    while (current->left != NULL) {
        current = current->left;
    }
    return current;
}

//função que devolve o livro 
void returnBook(Book* root, char* title, char* username, char* password) {
    
    if (compareStrings(title, root->title) == 0) {
        if (root->amount < root->maxAmount) { // Verifica se o livro foi alugado
            for (int i = 0; i < MAX; i++) {
                if (root->rentedBy[i] != NULL && strnicmp(root->rentedBy[i]->name, username, strlen(username)) == 0) {
                    if (root->rentedBy[i]->passwordhash == hashPassword(password)) {
                        free(root->rentedBy[i]); // Libera a memória do usuário
                        root->rentedBy[i] = NULL; // Marca como disponível
                        break;
                    } else {
                        printf("Senha incorreta!\n");
                        return;
                    }
                }
            }
            root->amount = root->amount + 1; // Incrementa a quantidade disponível
            printf("Livro devolvido com sucesso!\n");
        } else {
            printf("Livro não foi retirado\n");
        }
        return;
    }
    if (compareStrings(title, root->title) < 0) {
        returnBook(root->left, title, username, password);
    } else {
        returnBook(root->right, title, username, password);
    }
}

//remoção do livro e equilibrio da arvore AVL aviso:(mais comentado para explicar o processo)
Book* removeBook(Book *root, char* title) {
    //no nulo
    if (root == NULL) {
        return root;
    }

    if (compareStrings(title, root->title) < 0) {
        root->left = removeBook(root->left, title);
    } else if (compareStrings(title, root->title) > 0) {
        root->right = removeBook(root->right, title);
    } else {
       

        //1 filho ou nada
        if (root->left == NULL || root->right == NULL) {
            Book* temp = root->left ? root->left : root->right;

            //limpa usuarios 
            for (int i = 0; i < MAX; i++) {
                if (root->rentedBy[i] != NULL) {
                    free(root->rentedBy[i]);
                }
            }

            if (temp == NULL) {
                // Sem filhos
                temp = root;
                root = NULL;
            } else {
                // 1 filho copia o conteúdo do filho para o nó atual
                *root = *temp; 
            }
            free(temp);
            
        } else {
            //dois filhos
            Book* temp = minValueNode(root->right);

            // Copia apenas os dados do sucessor para o nó atual
            strcpy(root->title, temp->title);
            strcpy(root->author, temp->author);
            root->amount = temp->amount;
            
            // Transfere os ponteiros de usuários alugados
            for (int i = 0; i < MAX; i++) {
                if (root->rentedBy[i] != NULL) free(root->rentedBy[i]); // Limpa o antigo
                root->rentedBy[i] = temp->rentedBy[i]; // Copia do sucessor
                temp->rentedBy[i] = NULL; // Zera no sucessor para não ser liberado indevidamente
            }

            // Deleta o sucessor lá embaixo na árvore
            root->right = removeBook(root->right, temp->title);
        }
    }

    // Se a árvore tinha só 1 nó e ele foi deletado
    if (root == NULL) {
        return root;
    }

    // altura atualizada
    root->height = 1 + max(Height(root->left), Height(root->right));

    //balanceamento 
    int balance = getBalance(root);

    //rotação esquerda
    if (balance > 1 && getBalance(root->left) >= 0)
        return rightRotate(root);

    //rotação esquerda direita
    if (balance > 1 && getBalance(root->left) < 0) {
        root->left = leftRotate(root->left);
        return rightRotate(root);
    }

    //rotação direita direita
    if (balance < -1 && getBalance(root->right) <= 0)
        return leftRotate(root);

    //rotação direita esquerda
    if (balance < -1 && getBalance(root->right) > 0) {
        root->right = rightRotate(root->right);
        return leftRotate(root);
    }

    return root;
}






int main(void){
    //iniciação do programa 
    Book* root = NULL;
    printf("Bem-vindo a biblioteca!\n");
    //começo do loop
    while(1){
        menu_adm();
        int choice;
        printf("Digite sua escolha: ");
        scanf("%d", &choice);
        //swich case para menu 
        switch(choice) {
            case 1:
                //colocar
                addBook(&root);
                break;
            case 2:
                {
                    //remover
                    char title[100];
                    printf("Digite o titulo do livro a ser removido: ");
                    scanf(" %[^\n]%*c", title);
                    lowercase(title); 
                    root = removeBook(root, title);
                }
                break;
            case 3:
                {
                    //buscar
                    char title[100];
                    printf("Digite o titulo do livro a ser buscado: ");
                    scanf(" %[^\n]%*c", title);
                    lowercase(title);
                    searchBook(root, title);
                }
                break;
            case 4:
                
                printBooks(root);
                break;
            case 5:
                {
                    //alugar
                    char title[100];
                    printf("Digite o titulo do livro a ser alugado: ");
                    scanf(" %[^\n]%*c", title);
                    lowercase(title);
                    rentBook(root, title);
                }
                break;
            case 6:
                {
                    //devolver
                    char title[100];
                    char username[100];
                    char password[100];
                    printf("Digite o titulo do livro a ser devolvido: ");
                    scanf(" %[^\n]%*c", title);
                    lowercase(title);

                    //verificar se o livro existe antes de pedir as informações do usuário
                    if (!verifyBook(root, title)) {
                        printf("Livro nao encontrado!\n");
                        break;
                    }

                    
                    printf("Digite o nome do usuario que esta devolvendo o livro: ");
                    scanf(" %[^\n]%*c", username);
                    printf("Digite a senha do usuario: ");
                    scanf(" %[^\n]%*c", password);

                    returnBook(root, title, username, password);
                }
                break;
            case 7:
                //sair e limpar 
                printf("Saindo...\n");
                freeBooks(root);
                return 0;
            default:
                //opção inválida
                printf("Opcao invalida! Tente novamente.\n");
        }
    }
   
    return 0;
}

