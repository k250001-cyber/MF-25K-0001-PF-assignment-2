//Momin Faisal 25k-0001
#include <stdio.h>
#include <string.h>

void reverseString(char s[]) {
    int len = strlen(s);
    int i = 0;
    int j = len - 1;
    char temp;

    while (i < j) {
        temp = s[i];
        s[i] = s[j];
        s[j] = temp;
        i++;
        j--;
    }
}

void toggleBits(char s[]) {
    int len = strlen(s);
    int mask = (1 << 2) | (1 << 5); 
    
    for (int i = 0; i < len; i++) {
        s[i] = s[i] ^ mask;
    }
}

void encodeMessage(char message[]) {
    reverseString(message);
    toggleBits(message);
}

void decodeMessage(char message[]) {
    toggleBits(message);
    reverseString(message);
}

int main() {
    int choice = 0;
    char message[1000];

    while (choice != 3) {
        printf("\n--- TCS Secure Messaging Tool ---\n");
        printf("1. Encode Message\n");
        printf("2. Decode Message\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        
        getchar();

        if (choice == 1) {
            printf("Enter message to encode: ");
            fgets(message, 1000, stdin);
            message[strcspn(message, "\n")] = 0;
            
            encodeMessage(message);
            printf("Encoded Message: %s\n", message);
            
        } else if (choice == 2) {
            printf("Enter message to decode: ");
            fgets(message, 1000, stdin);
            message[strcspn(message, "\n")] = 0;

            decodeMessage(message);
            printf("Decoded Message: %s\n", message);
            
        } else if (choice == 3) {
            printf("Exiting tool.\n");
            
        } else {
            printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}
