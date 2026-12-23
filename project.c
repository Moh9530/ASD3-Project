#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <time.h>

struct Stop {
    int id;
    char address[100];
    struct Stop *prev;
    struct Stop *next;
};

struct HubNode {
    int hubId;
    char name[100];
    struct HubNode *left;
    struct HubNode *right;
};

struct Graph {
    int numVertices;
    char cityNames[100][50];
    int adjMatrix[100][100];
};

void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

struct Stop *createStop(int id, char address[]) {
    struct Stop *newNode = (struct Stop *)malloc(sizeof(struct Stop));
    if (newNode != NULL) {
        newNode->id = id;
        strncpy(newNode->address, address, sizeof(newNode->address) - 1);
        newNode->address[sizeof(newNode->address) - 1] = '\0';
        newNode->prev = NULL;
        newNode->next = NULL;
    }
    return newNode;
}

int stopExists(struct Stop *head, int id) {
    struct Stop *temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            return 1;
        }
        temp = temp->next;
    }
    return 0;
}

struct Stop *addUrgentStop(struct Stop *head, int id, char address[]) {
    if (stopExists(head, id)) {
        printf("Stop ID %d already exists.\n", id);
        return head;
    }
    struct Stop *newNode = createStop(id, address);
    if (newNode == NULL) {
        return head;
    }
    if (head == NULL) {
        return newNode;
    }
    newNode->next = head;
    head->prev = newNode;
    return newNode;
}

struct Stop *deleteStop(struct Stop *head, int id) {
    if (head == NULL) {
        printf("Delivery list is empty.\n");
        return NULL;
    }

    struct Stop *temp = head;
    while (temp != NULL && temp->id != id) {
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("Stop ID %d not found.\n", id);
        return head;
    }

    if (temp->prev != NULL) {
        temp->prev->next = temp->next;
    } else {
        head = temp->next;
    }

    if (temp->next != NULL) {
        temp->next->prev = temp->prev;
    }

    printf("Stop ID %d removed.\n", id);
    free(temp);
    return head;
}

void printStops(struct Stop *head) {
    if (head == NULL) {
        printf("No delivery stops scheduled.\n");
        return;
    }
    struct Stop *temp = head;
    int pos = 1;
    while (temp != NULL) {
        printf("%d. [ID: %d] %s\n", pos, temp->id, temp->address);
        temp = temp->next;
        pos++;
    }
}

void freeStops(struct Stop *head) {
    struct Stop *temp = head;
    while (temp != NULL) {
        struct Stop *nextNode = temp->next;
        free(temp);
        temp = nextNode;
    }
}

struct HubNode *createHub(int hubId, char name[]) {
    struct HubNode *newNode = (struct HubNode *)malloc(sizeof(struct HubNode));
    if (newNode != NULL) {
        newNode->hubId = hubId;
        strncpy(newNode->name, name, sizeof(newNode->name) - 1);
        newNode->name[sizeof(newNode->name) - 1] = '\0';
        newNode->left = NULL;
        newNode->right = NULL;
    }
    return newNode;
}

struct HubNode *insertHub(struct HubNode *root, int hubId, char name[]) {
    if (root == NULL) {
        return createHub(hubId, name);
    }
    if (hubId < root->hubId) {
        root->left = insertHub(root->left, hubId, name);
    } else if (hubId > root->hubId) {
        root->right = insertHub(root->right, hubId, name);
    } else {
        printf("Hub ID %d already exists.\n", hubId);
    }
    return root;
}

struct HubNode *searchHub(struct HubNode *root, int hubId) {
    if (root == NULL || root->hubId == hubId) {
        return root;
    }
    if (hubId < root->hubId) {
        return searchHub(root->left, hubId);
    }
    return searchHub(root->right, hubId);
}

void displayHubsInOrder(struct HubNode *root) {
    if (root == NULL) {
        return;
    }
    displayHubsInOrder(root->left);
    printf("Hub ID: %d | Name: %s\n", root->hubId, root->name);
    displayHubsInOrder(root->right);
}

void freeHubs(struct HubNode *root) {
    if (root == NULL) {
        return;
    }
    freeHubs(root->left);
    freeHubs(root->right);
    free(root);
}

void initGraph(struct Graph *g, int vertices) {
    if (vertices < 0) {
        vertices = 0;
    }
    if (vertices > 100) {
        vertices = 100;
    }
    g->numVertices = vertices;
    for (int i = 0; i < vertices; i++) {
        g->cityNames[i][0] = '\0';
        for (int j = 0; j < vertices; j++) {
            g->adjMatrix[i][j] = 0;
        }
    }
}

void addCity(struct Graph *g, int index, char name[]) {
    if (index >= 0 && index < g->numVertices) {
        strncpy(g->cityNames[index], name, sizeof(g->cityNames[index]) - 1);
        g->cityNames[index][sizeof(g->cityNames[index]) - 1] = '\0';
    }
}

void addEdge(struct Graph *g, int u, int v, int weight) {
    if (u >= 0 && u < g->numVertices && v >= 0 && v < g->numVertices && weight > 0) {
        g->adjMatrix[u][v] = weight;
        g->adjMatrix[v][u] = weight;
    }
}

int canReach(struct Graph *g, int start, int target) {
    if (start < 0 || start >= g->numVertices || target < 0 || target >= g->numVertices) {
        return 0;
    }

    int visited[100] = {0};
    int queue[100];
    int front = 0;
    int rear = 0;

    visited[start] = 1;
    queue[rear] = start;
    rear++;

    while (front < rear) {
        int current = queue[front];
        front++;

        if (current == target) {
            return 1;
        }

        for (int i = 0; i < g->numVertices; i++) {
            if (g->adjMatrix[current][i] > 0 && !visited[i]) {
                visited[i] = 1;
                queue[rear] = i;
                rear++;
            }
        }
    }

    return 0;
}

void printPath(struct Graph *g, int parent[], int current) {
    if (parent[current] == -1) {
        printf("%s", g->cityNames[current]);
        return;
    }
    printPath(g, parent, parent[current]);
    printf(" -> %s", g->cityNames[current]);
}

void dijkstra(struct Graph *g, int start, int target) {
    if (start < 0 || start >= g->numVertices || target < 0 || target >= g->numVertices) {
        printf("Invalid city index.\n");
        return;
    }

    int dist[100];
    int visited[100];
    int parent[100];

    for (int i = 0; i < g->numVertices; i++) {
        dist[i] = INT_MAX;
        visited[i] = 0;
        parent[i] = -1;
    }

    dist[start] = 0;

    for (int count = 0; count < g->numVertices - 1; count++) {
        int minDist = INT_MAX;
        int u = -1;

        for (int i = 0; i < g->numVertices; i++) {
            if (!visited[i] && dist[i] < minDist) {
                minDist = dist[i];
                u = i;
            }
        }

        if (u == -1) {
            break;
        }

        visited[u] = 1;

        for (int v = 0; v < g->numVertices; v++) {
            int w = g->adjMatrix[u][v];
            if (!visited[v] && w > 0 && dist[u] != INT_MAX && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                parent[v] = u;
            }
        }
    }

    if (dist[target] == INT_MAX) {
        printf("No route found from %s to %s.\n", g->cityNames[start], g->cityNames[target]);
    } else {
        printf("Shortest distance: %d km\n", dist[target]);
        printf("Route: ");
        printPath(g, parent, target);
        printf("\n");
    }
}

void runBenchmark() {
    int sizes[4] = {10, 100, 1000, 10000};
    printf("\n--- Graph Dijkstra Benchmark ---\n");
    for (int s = 0; s < 4; s++) {
        int n = sizes[s];
        int *mat = (int *)malloc((size_t)n * n * sizeof(int));
        int *dist = (int *)malloc((size_t)n * sizeof(int));
        int *visited = (int *)malloc((size_t)n * sizeof(int));
        if (mat == NULL || dist == NULL || visited == NULL) {
            printf("Size %d: memory allocation failed\n", n);
            free(mat);
            free(dist);
            free(visited);
            continue;
        }

        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                mat[(size_t)i * n + j] = 0;
            }
            dist[i] = INT_MAX;
            visited[i] = 0;
        }
        for (int i = 0; i < n - 1; i++) {
            mat[(size_t)i * n + (i + 1)] = (i % 50) + 1;
            mat[(size_t)(i + 1) * n + i] = (i % 50) + 1;
        }

        clock_t start = clock();
        dist[0] = 0;
        for (int count = 0; count < n - 1; count++) {
            int minDist = INT_MAX;
            int u = -1;
            for (int i = 0; i < n; i++) {
                if (!visited[i] && dist[i] < minDist) {
                    minDist = dist[i];
                    u = i;
                }
            }
            if (u == -1) {
                break;
            }
            visited[u] = 1;
            for (int v = 0; v < n; v++) {
                int w = mat[(size_t)u * n + v];
                if (!visited[v] && w > 0 && dist[u] != INT_MAX && dist[u] + w < dist[v]) {
                    dist[v] = dist[u] + w;
                }
            }
        }
        clock_t end = clock();

        double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
        printf("Vertices: %d | Time: %.6f seconds\n", n, elapsed);

        free(mat);
        free(dist);
        free(visited);
    }
}

void printCities(struct Graph *g) {
    printf("\nCities in Road Network:\n");
    for (int i = 0; i < g->numVertices; i++) {
        printf("%d. %s\n", i, g->cityNames[i]);
    }
}

void printMemoryInfo() {
    printf("\n--- Memory Overhead (sizeof) ---\n");
    printf("sizeof(int):            %zu bytes\n", sizeof(int));
    printf("sizeof(struct Stop):    %zu bytes (includes prev & next pointers)\n", sizeof(struct Stop));
    printf("sizeof(struct HubNode): %zu bytes (includes left & right pointers)\n", sizeof(struct HubNode));
}

int main() {
    struct Stop *stopHead = NULL;
    struct HubNode *hubRoot = NULL;
    struct Graph roadMap;

    initGraph(&roadMap, 6);
    addCity(&roadMap, 0, "Main Warehouse");
    addCity(&roadMap, 1, "Sidi Bel Abbes");
    addCity(&roadMap, 2, "Oran");
    addCity(&roadMap, 3, "Tlemcen");
    addCity(&roadMap, 4, "Algiers");
    addCity(&roadMap, 5, "Isolated City");

    addEdge(&roadMap, 0, 1, 20);
    addEdge(&roadMap, 1, 2, 85);
    addEdge(&roadMap, 1, 3, 90);
    addEdge(&roadMap, 2, 4, 430);
    addEdge(&roadMap, 3, 4, 520);

    hubRoot = insertHub(hubRoot, 100, "Main Warehouse");
    hubRoot = insertHub(hubRoot, 50, "Sidi Bel Abbes Hub");
    hubRoot = insertHub(hubRoot, 150, "Oran Hub");
    hubRoot = insertHub(hubRoot, 75, "Tlemcen Hub");

    int choice;
    int id;
    int start;
    int target;
    char text[100];

    do {
        printf("\n=== Regional Delivery and Dispatch Planner ===\n");
        printf("1. Add urgent delivery stop\n");
        printf("2. Delete cancelled stop\n");
        printf("3. Print all delivery stops\n");
        printf("4. Insert hub (BST)\n");
        printf("5. Search hub by ID (BST)\n");
        printf("6. Display all hubs sorted (BST)\n");
        printf("7. Check city reachability (BFS)\n");
        printf("8. Find shortest route (Dijkstra)\n");
        printf("9. Run graph speed benchmark (10 to 10000)\n");
        printf("10. Show pointer memory sizes\n");
        printf("0. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number.\n");
            clearInputBuffer();
            choice = -1;
            continue;
        }
        clearInputBuffer();

        if (choice == 1) {
            printf("Enter stop ID: ");
            if (scanf("%d", &id) != 1) {
                printf("Invalid stop ID.\n");
                clearInputBuffer();
                continue;
            }
            clearInputBuffer();
            printf("Enter address: ");
            fgets(text, sizeof(text), stdin);
            text[strcspn(text, "\n")] = '\0';
            stopHead = addUrgentStop(stopHead, id, text);
        } else if (choice == 2) {
            printf("Enter stop ID to delete: ");
            if (scanf("%d", &id) != 1) {
                printf("Invalid stop ID.\n");
                clearInputBuffer();
                continue;
            }
            clearInputBuffer();
            stopHead = deleteStop(stopHead, id);
        } else if (choice == 3) {
            printStops(stopHead);
        } else if (choice == 4) {
            printf("Enter hub ID: ");
            if (scanf("%d", &id) != 1) {
                printf("Invalid hub ID.\n");
                clearInputBuffer();
                continue;
            }
            clearInputBuffer();
            printf("Enter hub name: ");
            fgets(text, sizeof(text), stdin);
            text[strcspn(text, "\n")] = '\0';
            hubRoot = insertHub(hubRoot, id, text);
        } else if (choice == 5) {
            printf("Enter hub ID to search: ");
            if (scanf("%d", &id) != 1) {
                printf("Invalid hub ID.\n");
                clearInputBuffer();
                continue;
            }
            clearInputBuffer();
            struct HubNode *found = searchHub(hubRoot, id);
            if (found != NULL) {
                printf("Found Hub -> ID: %d | Name: %s\n", found->hubId, found->name);
            } else {
                printf("Hub ID %d not found.\n", id);
            }
        } else if (choice == 6) {
            displayHubsInOrder(hubRoot);
        } else if (choice == 7) {
            printCities(&roadMap);
            printf("Enter start city index: ");
            if (scanf("%d", &start) != 1) {
                printf("Invalid input.\n");
                clearInputBuffer();
                continue;
            }
            printf("Enter target city index: ");
            if (scanf("%d", &target) != 1) {
                printf("Invalid input.\n");
                clearInputBuffer();
                continue;
            }
            clearInputBuffer();
            if (start < 0 || start >= roadMap.numVertices || target < 0 || target >= roadMap.numVertices) {
                printf("Invalid city index.\n");
            } else if (canReach(&roadMap, start, target)) {
                printf("%s IS reachable from %s.\n", roadMap.cityNames[target], roadMap.cityNames[start]);
            } else {
                printf("%s is NOT reachable from %s.\n", roadMap.cityNames[target], roadMap.cityNames[start]);
            }
        } else if (choice == 8) {
            printCities(&roadMap);
            printf("Enter start city index: ");
            if (scanf("%d", &start) != 1) {
                printf("Invalid input.\n");
                clearInputBuffer();
                continue;
            }
            printf("Enter target city index: ");
            if (scanf("%d", &target) != 1) {
                printf("Invalid input.\n");
                clearInputBuffer();
                continue;
            }
            clearInputBuffer();
            dijkstra(&roadMap, start, target);
        } else if (choice == 9) {
            runBenchmark();
        } else if (choice == 10) {
            printMemoryInfo();
        } else if (choice != 0) {
            printf("Invalid choice.\n");
        }
    } while (choice != 0);

    freeStops(stopHead);
    freeHubs(hubRoot);

    return 0;
}