#include <stdio.h>
#include <string.h>

typedef struct {
    int id;
    int popularity;
    int lastAccess;
    int valid;
} Book;
int main() {
    int capacity, Q;
    scanf("%d %d",&capacity, &Q);
    
    Book shelf[capacity];
    for (int i=0; i<capacity;i++)
        shelf[i].valid=0;
    int time = 0;

    for (int q = 0; q < Q; q++) {
        char op[10];
        scanf("%s", op);

        if (strcmp(op,"ADD") == 0) {
            int x, y;
            scanf("%d %d",&x,&y);
            time++;

            int found = -1;
            for (int i=0;i<capacity;i++) {
                if (shelf[i].valid && shelf[i].id == x) {
                    found = i;
                    break;
                }
            }

            if (found != -1) {
                shelf[found].popularity = y;
                shelf[found].lastAccess = time;
            } else {
                int empty = -1;
                for (int i=0;i<capacity;i++) {
                    if (!shelf[i].valid) {
                        empty = i;
                        break;
                    }
                }

                if (empty != -1) {
                    shelf[empty].id = x;
                    shelf[empty].popularity = y;
                    shelf[empty].lastAccess = time;
                    shelf[empty].valid = 1;
                } else {
                    int lruIndex = -1;
                    int minAccess = 999999;
                    for (int i = 0; i < capacity; i++) {
                        if (shelf[i].lastAccess < minAccess) {
                            minAccess = shelf[i].lastAccess;
                            lruIndex = i;
                        }
                    }

                    shelf[lruIndex].id = x;
                    shelf[lruIndex].popularity = y;
                    shelf[lruIndex].lastAccess = time;
                    shelf[lruIndex].valid = 1;
                }
            }
        } else if (strcmp(op, "ACCESS") == 0) {
            int x;
            scanf("%d", &x);
            time++;

            int found = -1;
            for (int i = 0; i < capacity; i++) {
                if (shelf[i].valid && shelf[i].id == x) {
                    found = i;
                    break;
                }
            }
            if (found == -1) {
                printf("-1\n");
            } else {
                shelf[found].lastAccess = time;
                printf("%d\n", shelf[found].popularity);
            }
        }
    }
    return 0;
}

