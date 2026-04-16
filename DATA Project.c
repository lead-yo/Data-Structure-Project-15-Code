#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 10
#define MAX 20

// ================= HASH TABLE =================
typedef struct Suspect {
    int id;
    char name[50];
    struct Suspect* next;
} Suspect;

Suspect* hashTable[TABLE_SIZE];

// Initialize hash table
void initHash() {
    for(int i = 0; i < TABLE_SIZE; i++)
        hashTable[i] = NULL;
}

int hashFunction(int id) {
    return id % TABLE_SIZE;
}

void insertHash(int id, char name[]) {
    int index = hashFunction(id);

    Suspect* newNode = (Suspect*)malloc(sizeof(Suspect));
    newNode->id = id;
    strcpy(newNode->name, name);
    newNode->next = hashTable[index];

    hashTable[index] = newNode;
}

void deleteHash(int id) {
    int index = hashFunction(id);
    Suspect *temp = hashTable[index], *prev = NULL;

    while (temp != NULL) {
        if (temp->id == id) {
            if (prev == NULL)
                hashTable[index] = temp->next;
            else
                prev->next = temp->next;

            free(temp);
            printf("Deleted from Hash!\n");
            return;
        }
        prev = temp;
        temp = temp->next;
    }
    printf("Not found in Hash!\n");
}

void searchHash(int id) {
    int index = hashFunction(id);
    Suspect* temp = hashTable[index];

    while (temp != NULL) {
        if (temp->id == id) {
            printf("Found: %s (ID: %d)\n", temp->name, id);
            return;
        }
        temp = temp->next;
    }
    printf("Not found!\n");
}

// ================= AVL TREE =================
typedef struct Node {
    int id;
    char name[50];
    int height;
    struct Node* left;
    struct Node* right;
} Node;

int height(Node* n) {
    return n ? n->height : 0;
}

int max(int a, int b) {
    return (a > b) ? a : b;
}

Node* createNode(int id, char name[]) {
    Node* node = (Node*)malloc(sizeof(Node));
    node->id = id;
    strcpy(node->name, name);
    node->left = node->right = NULL;
    node->height = 1;
    return node;
}

// Rotations
Node* rightRotate(Node* y) {
    Node* x = y->left;
    Node* T2 = x->right;

    x->right = y;
    y->left = T2;

    y->height = max(height(y->left), height(y->right)) + 1;
    x->height = max(height(x->left), height(x->right)) + 1;

    return x;
}

Node* leftRotate(Node* x) {
    Node* y = x->right;
    Node* T2 = y->left;

    y->left = x;
    x->right = T2;

    x->height = max(height(x->left), height(x->right)) + 1;
    y->height = max(height(y->left), height(y->right)) + 1;

    return y;
}

int getBalance(Node* n) {
    return n ? height(n->left) - height(n->right) : 0;
}

Node* insertAVL(Node* node, int id, char name[]) {
    if (node == NULL)
        return createNode(id, name);

    if (id < node->id)
        node->left = insertAVL(node->left, id, name);
    else if (id > node->id)
        node->right = insertAVL(node->right, id, name);
    else
        return node;

    node->height = 1 + max(height(node->left), height(node->right));

    int balance = getBalance(node);

    // Rotations
    if (balance > 1 && id < node->left->id)
        return rightRotate(node);

    if (balance < -1 && id > node->right->id)
        return leftRotate(node);

    if (balance > 1 && id > node->left->id) {
        node->left = leftRotate(node->left);
        return rightRotate(node);
    }

    if (balance < -1 && id < node->right->id) {
        node->right = rightRotate(node->right);
        return leftRotate(node);
    }

    return node;
}

// Inorder
void inorder(Node* root) {
    if (root) {
        inorder(root->left);
        printf("ID: %d, Name: %s\n", root->id, root->name);
        inorder(root->right);
    }
}

// ================= GRAPH (Adj List + BFS + DFS) =================
typedef struct GNode {
    int v;
    struct GNode* next;
} GNode;

GNode* adj[MAX];
int visited[MAX];

// mapping ID → index
int idMap[MAX], idCount = 0;

int getIndex(int id) {
    for(int i = 0; i < idCount; i++) {
        if(idMap[i] == id)
            return i;
    }
    idMap[idCount] = id;
    return idCount++;
}

void addEdge(int id1, int id2) {
    int u = getIndex(id1);
    int v = getIndex(id2);

    GNode* newNode = (GNode*)malloc(sizeof(GNode));
    newNode->v = v;
    newNode->next = adj[u];
    adj[u] = newNode;

    newNode = (GNode*)malloc(sizeof(GNode));
    newNode->v = u;
    newNode->next = adj[v];
    adj[v] = newNode;
}

// DFS
void DFS(int v) {
    visited[v] = 1;
    printf("%d ", idMap[v]);

    for(GNode* temp = adj[v]; temp; temp = temp->next) {
        if(!visited[temp->v])
            DFS(temp->v);
    }
}

// BFS
void BFS(int start) {
    int queue[MAX], front = 0, rear = 0;

    visited[start] = 1;
    queue[rear++] = start;

    while(front < rear) {
        int u = queue[front++];
        printf("%d ", idMap[u]);

        for(GNode* temp = adj[u]; temp; temp = temp->next) {
            if(!visited[temp->v]) {
                visited[temp->v] = 1;
                queue[rear++] = temp->v;
            }
        }
    }
}

// ================= MAIN =================
int main() {
    Node* root = NULL;
    initHash();

    int choice, id, id2;
    char name[50];

    printf("=========================================\n");
    printf("   CRIME RECORD & INVESTIGATION SYSTEM   \n");
    printf("=========================================\n");

    while (1) {
        printf("\n-----------------------------------------\n");
        printf(" MAIN MENU\n");
        printf("-----------------------------------------\n");
        printf("1  Add New Suspect\n");
        printf("2  Search Suspect by ID\n");
        printf("3  Show All Suspects (Sorted)\n");
        printf("4  Delete Suspect\n");
        printf("5  Add Relationship Between Suspects\n");
        printf("6  Show Connections (DFS)\n");
        printf("7  Show Connections (BFS)\n");
        printf("8  Exit System\n");
        printf("-----------------------------------------\n");
        printf("Enter your choice (1-8): ");

        scanf("%d", &choice);

        switch (choice) {

        // ================= ADD SUSPECT =================
        case 1:
            printf("\n--- ADD NEW SUSPECT ---\n");
            printf("Enter Suspect ID (numbers only): ");
            scanf("%d", &id);

            printf("Enter Suspect Name (one word): ");
            scanf("%s", name);

            insertHash(id, name);
            root = insertAVL(root, id, name);

            printf("✔ Suspect successfully added!\n");
            break;

        // ================= SEARCH =================
        case 2:
            printf("\n--- SEARCH SUSPECT ---\n");
            printf("Enter Suspect ID to search: ");
            scanf("%d", &id);

            searchHash(id);
            break;

        // ================= SHOW ALL =================
        case 3:
            printf("\n--- LIST OF ALL SUSPECTS ---\n");
            printf("(Sorted by ID using AVL Tree)\n\n");

            inorder(root);
            break;

        // ================= DELETE =================
        case 4:
            printf("\n--- DELETE SUSPECT ---\n");
            printf("Enter Suspect ID to delete: ");
            scanf("%d", &id);

            deleteHash(id);
            printf("✔ If ID existed, it has been removed.\n");
            break;

        // ================= ADD RELATIONSHIP =================
        case 5:
            printf("\n--- ADD RELATIONSHIP ---\n");
            printf("Connect two suspects (example: 101 205)\n");
            printf("Enter First Suspect ID: ");
            scanf("%d", &id);
            printf("Enter Second Suspect ID: ");
            scanf("%d", &id2);

            addEdge(id, id2);
            printf("✔ Relationship added successfully!\n");
            break;

        // ================= DFS =================
        case 6:
            printf("\n--- DEPTH FIRST SEARCH ---\n");
            printf("Enter starting suspect ID: ");
            scanf("%d", &id);

            for(int i=0;i<MAX;i++) visited[i]=0;

            printf("Connection chain (DFS): ");
            DFS(getIndex(id));
            printf("\n");
            break;

        // ================= BFS =================
        case 7:
            printf("\n--- BREADTH FIRST SEARCH ---\n");
            printf("Enter starting suspect ID: ");
            scanf("%d", &id);

            for(int i=0;i<MAX;i++) visited[i]=0;

            printf("Connection chain (BFS): ");
            BFS(getIndex(id));
            printf("\n");
            break;

        // ================= EXIT =================
        case 8:
            printf("\nSaving data & exiting system...\n");
            printf("Thank you for using Crime Investigation System.\n");
            exit(0);

        default:
            printf("\nInvalid choice! Please enter 1-8.\n");
        }
    }
}

