
#include <stdio.h>
#include <string.h>

char city[20][30];
int adj[20][20];
int visited[20];
int n;

// Create graph
void createGraph()
{
    int i, j, roads;

    printf("Enter number of cities (1-20): ");
    if(scanf("%d", &n) != 1 || n < 1 || n > 20) { n = 0; printf("Invalid number of cities.\n"); return; }

    for(i = 0; i < n; i++)
    {
        printf("Enter city %d name: ", i + 1);
        scanf(" %[^\n]", city[i]);
    }

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
            adj[i][j] = 0;
    }

    printf("Enter number of roads: ");
    if(scanf("%d", &roads) != 1 || roads < 0 || roads > n * (n - 1) / 2) { n = 0; printf("Invalid number of roads.\n"); return; }

    for(i = 0; i < roads; i++)
    {
        int u, v;

        printf("Enter city numbers connected by road: ");
        scanf("%d%d", &u, &v);

        if(u < 1 || u > n || v < 1 || v > n || u == v) { printf("Invalid road endpoints.\n"); i--; continue; }
        adj[u-1][v-1] = 1;
        adj[v-1][u-1] = 1;
    }

    printf("Graph created successfully!\n");
}

// Display graph
void displayGraph()
{
    int i, j;

    if(n <= 0) { printf("\nCreate the graph first.\n"); return; }
    printf("\nAdjacency Matrix:\n");

    for(i = 0; i < n; i++)
    {
        for(j = 0; j < n; j++)
            printf("%d ", adj[i][j]);

        printf("\n");
    }
}

// Find city position
int findCity(char name[])
{
    int i;

    for(i = 0; i < n; i++)
    {
        if(strcmp(city[i], name) == 0)
            return i;
    }

    return -1;
}

// DFS traversal
void DFS(int v)
{
    int i;

    visited[v] = 1;

    for(i = 0; i < n; i++)
    {
        if(adj[v][i] == 1 && visited[i] == 0)
        {
            printf("%s\n", city[i]);
            DFS(i);
        }
    }
}

// Print reachable cities
void reachableCities()
{
    char name[30];
    int v, i, found = 0;

    if(n <= 0) { printf("\nCreate the graph first.\n"); return; }
    printf("Enter starting city: ");
    scanf(" %[^\n]", name);

    v = findCity(name);

    if(v == -1)
    {
        printf("City not found!\n");
        return;
    }

    for(i = 0; i < n; i++)
        visited[i] = 0;

    printf("Cities reachable from %s:\n", city[v]);

    visited[v] = 1;

    for(i = 0; i < n; i++)
    {
        if(adj[v][i] == 1 && visited[i] == 0)
        {
            printf("%s\n", city[i]);
            found = 1;
            DFS(i);
        }
    }

    if(found == 0)
        printf("No other cities reachable!\n");
}

// Check connectivity
void checkConnection()
{
    char a[30], b[30];
    int u, v, i;

    if(n <= 0) { printf("\nCreate the graph first.\n"); return; }
    printf("Enter first city: ");
    scanf(" %[^\n]", a);

    printf("Enter second city: ");
    scanf(" %[^\n]", b);

    u = findCity(a);
    v = findCity(b);

    if(u == -1 || v == -1)
    {
        printf("City not found!\n");
        return;
    }

    for(i = 0; i < n; i++)
        visited[i] = 0;

    DFS(u);

    if(visited[v] == 1)
        printf("Cities are connected.\n");
    else
        printf("Cities are not connected.\n");
}

// Main function
int main()
{
    int choice;

    while(1)
    {
        printf("\n--- CITY CONNECTIVITY SYSTEM ---\n");
        printf("1. Create Graph\n");
        printf("2. Display Graph\n");
        printf("3. Find Reachable Cities\n");
        printf("4. Check Connection\n");
        printf("5. Exit\n");

        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                createGraph();
                break;

            case 2:
                displayGraph();
                break;

            case 3:
                reachableCities();
                break;

            case 4:
                checkConnection();
                break;

            case 5:
                return 0;

            default:
                printf("Invalid choice!\n");
        }
    }
}
