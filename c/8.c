#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define maxLen 5000

struct role {
    int num;
    char name[51];
    int attack;
    int defense;
    int health;
};

typedef struct role Role;

int compareRoles(const void *a, const void *b) {
    Role *roleA = (Role *)a;
    Role *roleB = (Role *)b;

    // 1. 比較攻擊力，攻擊力大的排在前面
    if (roleB->attack != roleA->attack) {
        return roleB->attack - roleA->attack; // Descending order
    }

    // 2. 如果攻擊力相同，比較防禦力，防禦力大的排在前面
    if (roleB->defense != roleA->defense) {
        return roleB->defense - roleA->defense; // Descending
    }

    // 3. 如果攻擊力和防禦力相同，則比較名字長度，長的排在前面
    int lenA = strlen(roleA->name);
    int lenB = strlen(roleB->name);
    if (lenA != lenB) {
        return lenB - lenA; // Descending
    }

    // 4. 如果攻擊力、防禦力和名字長度都相同，則比較名字的字典序
    return strcmp(roleA->name, roleB->name); // Ascending
}

int main() {
    int n;  // 操作數量
    scanf("%d", &n); 

    Role roles[n];

    for (int i = 0; i < n; i++) {
        int num = 0;
        char name[51] = {0}; 
        int attack = 0;
        int defense = 0;
        int health = 0;

        // Read
        scanf("%d %50s %d %d %d", &num, name, &attack, &defense, &health);

        // Store
        roles[i].num = num;
        strcpy(roles[i].name, name);
        roles[i].attack = attack;
        roles[i].defense = defense;
        roles[i].health = health;
    }

    // Sort
    qsort(roles, n, sizeof(Role), compareRoles);

    // Output
    for (int i = 0; i < n; i++) {
        printf("%03d %-10s %-3d %-3d %-d\n", roles[i].num, roles[i].name, roles[i].attack, roles[i].defense, roles[i].health);
    }

    return 0;
}