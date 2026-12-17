
#include <stdio.h>

#define CAPACITY 100

void printArray(int arr[], int length) {
    printf("Array: [");

    for (int i = 0; i < length; i++) {
        printf("%d", arr[i]);

        if (i < length - 1)
            printf(", ");
    }

    printf("] | Length: %d\n", length);
}

int insert(int arr[], int *length, int index, int value) {
    if (*length >= CAPACITY || index < 0 || index > *length)
        return 0;

    for (int i = *length; i > index; i--) {
        arr[i] = arr[i - 1];
    }

    arr[index] = value;
    (*length)++;

    return 1;
}

int deleteAt(int arr[], int *length, int index) {
    if (index < 0 || index >= *length)
        return 0;

    for (int i = index; i < *length - 1; i++) {
        arr[i] = arr[i + 1];
    }

    (*length)--;

    return 1;
}

int search(int arr[], int length, int value) {
    for (int i = 0; i < length; i++) {
        if (arr[i] == value)
            return i;
    }

    return -1;
}

int main() {
    int arr[CAPACITY];
    int length = 0;

    printf("Initial:\n");
    printArray(arr, length);

    printf("\n1. Insert(0, 8)\n");
    insert(arr, &length, 0, 8);
    printArray(arr, length);

    printf("\n2. Insert(1, 3)\n");
    insert(arr, &length, 1, 3);
    printArray(arr, length);

    printf("\n3. Insert(0, 1)\n");
    insert(arr, &length, 0, 1);
    printArray(arr, length);

    printf("\n4. Insert(2, 5)\n");
    insert(arr, &length, 2, 5);
    printArray(arr, length);

    printf("\n5. Delete(0)\n");
    deleteAt(arr, &length, 0);
    printArray(arr, length);

    printf("\n6. Search(5)\n");
    int position = search(arr, length, 5);

    printf("Position returned: %d\n", position);

    return 0;
}
