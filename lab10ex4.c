#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TABLE_SIZE 100
#define MAX_WORD 50
#define MAX_DEF 200

// nod din lista inlantuita (pentru chaining)
typedef struct Node
{
    char key[MAX_WORD];  // cuvantul (cheia)
    char value[MAX_DEF]; // definitia (valoarea)
    struct Node *next;   // pointer la urmatorul nod din lista
} Node;

Node *hashTable[TABLE_SIZE];

// hash: sumeaza codurile ASCII ale literelor din cuvant si returneaza restul impartirii la TABLE_SIZE.
unsigned int hash(const char *key)
{
    unsigned int hashValue = 0;
    for (int i = 0; key[i] != '\0'; i++)
    {
        hashValue += (unsigned char)key[i];
    }
    return hashValue % TABLE_SIZE;
}

void initTable()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        hashTable[i] = NULL;
    }
}

void insert(const char *key, const char *value)
{
    unsigned int index = hash(key);

    Node *current = hashTable[index];
    while (current != NULL)
    {
        if (strcmp(current->key, key) == 0)
        {
            strcpy(current->value, value);
            printf("Cuvantul '%s' a fost actualizat.\n", key);
            return;
        }
        current = current->next;
    }

    Node *newNode = (Node *)malloc(sizeof(Node));
    strcpy(newNode->key, key);
    strcpy(newNode->value, value);
    newNode->next = hashTable[index];
    hashTable[index] = newNode;
}

const char *search(const char *key)
{
    unsigned int index = hash(key);

    Node *current = hashTable[index];
    while (current != NULL)
    {
        if (strcmp(current->key, key) == 0)
        {
            return current->value;
        }
        current = current->next;
    }
    return NULL;
}

int delete(const char *key)
{
    unsigned int index = hash(key);

    Node *current = hashTable[index];
    Node *prev = NULL;

    while (current != NULL)
    {
        if (strcmp(current->key, key) == 0)
        {

            if (prev == NULL)
            {

                hashTable[index] = current->next;
            }
            else
            {

                prev->next = current->next;
            }
            free(current);
            return 1;
        }
        prev = current;
        current = current->next;
    }
    return 0;
}

void printDictionary()
{
    printf("\nDICTIONAR:\n");
    int count = 0;
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        Node *current = hashTable[i];
        while (current != NULL)
        {
            printf(" %s -> %s\n", current->key, current->value);
            current = current->next;
            count++;
        }
    }
    if (count == 0)
        printf("  (gol)\n");
    printf("Total cuvinte: %d\n", count);
}

void freeDictionary()
{
    for (int i = 0; i < TABLE_SIZE; i++)
    {
        Node *current = hashTable[i];
        while (current != NULL)
        {
            Node *temp = current;
            current = current->next;
            free(temp);
        }
        hashTable[i] = NULL;
    }
}

void printMenu()
{
    printf("\n--- MENIU ---\n");
    printf("1. Cauta definitia unui cuvant\n");
    printf("2. Sterge un cuvant\n");
    printf("3. Afiseaza tot dictionarul\n");
    printf("0. Iesire\n");
    printf("Alege optiunea: ");
}

void readLine(char *buffer, int size)
{
    if (fgets(buffer, size, stdin) != NULL)
    {
        // eliminam newline-ul de la final daca exista
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n')
        {
            buffer[len - 1] = '\0';
        }
    }
}

int main()
{
    initTable();
    insert("algoritm", "secventa finita de pasi pentru rezolvarea unei probleme");
    insert("heap", "structura de date arbore binar complet cu proprietatea de heap");
    insert("graf", "structura de date formata din noduri si muchii");
    insert("hash", "valoare obtinuta prin aplicarea unei functii pe o cheie");
    insert("recursivitate", "functie care se apeleaza pe sine");
    printDictionary();

    int option;
    char key[MAX_WORD];
    char value[MAX_DEF];

    while (1)
    {
        printMenu();

        if (scanf("%d", &option) != 1)
        {
            // input invalid - curatam buffer-ul si reluam
            printf(">> Input invalid! Te rog introdu un numar.\n");
            while (getchar() != '\n')
                ; // golim buffer-ul stdin
            continue;
        }
        getchar(); // consumam newline-ul ramas dupa scanf

        switch (option)
        {
        case 1: // CAUTARE
            printf("Introdu cuvantul de cautat: ");
            readLine(key, MAX_WORD);
            if (strlen(key) == 0)
            {
                printf(">> Cuvantul nu poate fi gol!\n");
                break;
            }
            {
                const char *def = search(key);
                if (def != NULL)
                {
                    printf(">> Definitia pentru '%s': %s\n", key, def);
                }
                else
                {
                    printf(">> Cuvantul '%s' nu exista in dictionar.\n", key);
                }
            }
            break;

        case 2: // STERGERE
            printf("Introdu cuvantul de sters: ");
            readLine(key, MAX_WORD);
            if (strlen(key) == 0)
            {
                printf(">> Cuvantul nu poate fi gol!\n");
                break;
            }
            if (delete(key))
            {
                printf(">> Cuvantul '%s' a fost sters cu succes.\n", key);
            }
            else
            {
                printf(">> Cuvantul '%s' nu exista, nimic de sters.\n", key);
            }
            break;

        case 3: // AFISARE COMPLETA
            printDictionary();
            break;

        case 0: // IESIRE
            freeDictionary();
            return 0;

        default:
            printf(">> Optiune invalida! Te rog alege intre 0 si 4.\n");
            break;
        }
    }

    freeDictionary();
    return 0;
}