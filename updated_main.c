#include <stdio.h>
#include <string.h>

#define MAX 50
#define LOW_STOCK 5
#define VOLT 10

struct Component {
    char type[30];
    char value[30];
    int qty;
};

int colorValue(char c[]) {
    if (strcmp(c, "black") == 0) return 0;
    if (strcmp(c, "brown") == 0) return 1;
    if (strcmp(c, "red") == 0) return 2;
    if (strcmp(c, "orange") == 0) return 3;
    if (strcmp(c, "yellow") == 0) return 4;
    if (strcmp(c, "green") == 0) return 5;
    if (strcmp(c, "blue") == 0) return 6;
    if (strcmp(c, "violet") == 0) return 7;
    if (strcmp(c, "grey") == 0 || strcmp(c, "gray") == 0) return 8;
    if (strcmp(c, "white") == 0) return 9;
    return -1;
}

float ResistanceValue(const char s[]) {
    float num = 0.0f;
        sscanf(s, "%f", &num);
        return num;
}

void decodeResistor() {
    char b1[20], b2[20], b3[20];
    printf("\nEnter 3 colours (lowercase, e.g., brown black red): ");
    scanf("%19s %19s %19s", b1, b2, b3);

    int v1 = colorValue(b1);
    int v2 = colorValue(b2);
    int v3 = colorValue(b3);

    if (v1 == -1 || v2 == -1 || v3 == -1) {
        printf("Invalid colour entered.\n");
        return;
    }

    long base = v1 * 10 + v2;
    long mult = 1;
    for (int i = 0; i < v3; i++) {
        mult *= 10;
    }
    double ohms = base * mult;

    if (ohms >= 1000000)
        printf("Resistance: %.2f M ohm\n", ohms / 1000000.0);
    else if (ohms >= 1000)
        printf("Resistance: %.2f k ohm\n", ohms / 1000.0);
    else
        printf("Resistance: %.0f ohm\n", ohms);
}

int main() {
    struct Component stock[MAX];
    int count = 0, choice;
    float resistance;

    do {
        printf("\n1. Add Component\n");
        printf("2. View All Components\n");
        printf("3. Decode 3-Band Resistor\n");
        printf("4. Exit\n");
        printf("Choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Please enter a valid number.\n");
            while (getchar() != '\n');
            continue;
        }

        switch (choice) {
            case 1: {
                char t[30], v[30];
                int q, found = -1;

                printf("Type: ");
                scanf("%29s", t);
                printf("Value: ");
                scanf("%29s", v);
                printf("Quantity: ");
                scanf("%d", &q);

                if (q <= 0) {
                    printf("Quantity must be positive.\n");
                    break;
                }

                for (int i = 0; i < count; i++) {
                    if (strcmp(stock[i].type, t) == 0 && strcmp(stock[i].value, v) == 0) {
                        found = i;
                        break;
                    }
                }

                if (found != -1) {
                    stock[found].qty += q;
                    printf("Updated existing item (S.No. %d). New qty: %d\n", found + 1, stock[found].qty);
                } else if (count < MAX) {
                    strcpy(stock[count].type, t);
                    strcpy(stock[count].value, v);
                    stock[count].qty = q;
                    count++;
                    printf("Added with S.No.: %d\n", count);
                } else {
                    printf("Array is full! Max limit is %d.\n", MAX);
                    break;
                }

                if (strcmp(t, "resistor") == 0) {
                    resistance = ResistanceValue(v);
                    if (resistance > 0.0f) {
                        float currentA = VOLT / resistance;
                        printf("The current through resistor = %.4fmA (voltage restricted to %dV and given value of resistor is %.1fk)\n",
                                currentA,VOLT, resistance);
                    }
                }
                break;
            }
            case 2: {
                if (count == 0) {
                    printf("No components found.\n");
                    break;
                }
                printf("\nS.No. | Type            | Value        | Qty | Status\n");
                printf("--------------------------------------------------------\n");
                for (int i = 0; i < count; i++) {
                    printf("%-5d | %-15s | %-12s | %-3d | %s\n",
                           i + 1,
                           stock[i].type,
                           stock[i].value,
                           stock[i].qty,
                           stock[i].qty <= LOW_STOCK ? "LOW STOCK" : "OK");
                }
                break;
            }
            case 3:
                decodeResistor();
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    } while (choice != 4);

    return 0;
}
