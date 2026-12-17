#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void hoanVi(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

// 1. Insertion Sort (dem so sanh va so lan dich chuyen - shifts)
void insertionSort(int a[], int n, long long *comp, long long *shift)  {
    *comp = 0;
    *shift = 0;
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0) {
            (*comp)++;
            if (a[j] > key) {
                a[j + 1] = a[j]; // dich phan tu sang phai
                (*shift)++;
                j--;
            } else {
                break;
            }
        }

        a[j + 1] = key;
    }
}

// 2. Selection Sort (dem so sanh va so lan hoan vi - swaps)
void selectionSort(int a[], int n, long long *comp, long long *swapCount) {
    *comp = 0;
    *swapCount = 0;

    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            (*comp)++;
            if (a[j] < a[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            hoanVi(&a[i], &a[min_idx]);
            (*swapCount)++;
        }
    }
}

// 3. Bubble Sort (dem so sanh va so lan hoan vi - swaps)
void bubbleSort(int a[], int n, long long *comp, long long *swapCount) {
    *comp = 0;
    *swapCount = 0;
    for (int i = 0; i < n - 1; i++) {

        int swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
            (*comp)++;
            if (a[j] > a[j + 1]) {
                hoanVi(&a[j], &a[j + 1]);
                (*swapCount)++;
                swapped = 1;
            }
        }
        if (swapped == 0) {
            break;
        }
    }
}

// 4. Quicksort (phan hoach Lomuto, chon pivot o cuoi)
int partition(int a[], int low, int high, long long *comp, long long *swapCount) {
    int pivot = a[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        (*comp)++;
        if (a[j] < pivot) {
            i++;
            if (i != j) {
                hoanVi(&a[i], &a[j]);
                (*swapCount)++;

            }
        }
    }
    if (i + 1 != high) {
        hoanVi(&a[i + 1], &a[high]);
        (*swapCount)++;
    }
    return i + 1;
}

void quickSort(int a[], int low, int high, long long *comp, long long *swapCount) {
    if (low < high) {
        int pi = partition(a, low, high, comp, swapCount);
        quickSort(a, low, pi - 1, comp, swapCount);
        quickSort(a, pi + 1, high, comp, swapCount);
    }
}

void taoMangNgauNhien(int a[], int n) {
    for (int i = 0; i < n; i++) {
        a[i] = rand() % 10000;
    }
}

void copyMang(int nguon[], int dich[], int n) {
    for (int i = 0; i < n;i++) {
        dich[i] = nguon[i];
    }
}

int main() {
    srand(time(NULL));

    int n = 5000;
    int *mangGoc = (int *)malloc(n * sizeof(int));
    int *mangCopy = (int *)malloc(n * sizeof(int));

    if (mangGoc == NULL || mangCopy == NULL) {
        printf("Khong du bo nho!\n");
        return 1;
    }

    // Tao 1 bo du lieu ngau nhien duy nhat
    taoMangNgauNhien(mangGoc,n);

    clock_t start, end;
    double thoiGian;
    long long soSanh, soDoiCho;

    printf("KET QUA SO SANH 4 THUAT TOAN SAP XEP (n = %d - Mang ngau nhien)\n", n);
    printf("+----------------+---------------+---------------+----------------+\n");
    printf("| Thuat toan     | Thoi gian (s) | So so sanh    | Swaps / Shifts |\n");
    printf("+----------------+---------------+---------------+----------------+\n");

    // 1. Insertion Sort
    copyMang(mangGoc, mangCopy, n);
    start = clock();
    insertionSort(mangCopy, n, &soSanh, &soDoiCho);
    end = clock();
    thoiGian = (double)(end - start) / CLOCKS_PER_SEC ;
    printf("| Insertion Sort | %-13.6f | %-13lld | %-14lld |\n", thoiGian, soSanh, soDoiCho);


    // 2. Selection Sort
    copyMang(mangGoc, mangCopy, n);
    start = clock();
    selectionSort(mangCopy, n, &soSanh, &soDoiCho);
    end = clock();
    thoiGian = (double)(end - start) / CLOCKS_PER_SEC;
    printf("| Selection Sort | %-13.6f | %-13lld | %-14lld |\n", thoiGian, soSanh, soDoiCho);

    // 3. Bubble Sort
    copyMang(mangGoc, mangCopy, n) ;
    start = clock();
    bubbleSort(mangCopy, n, &soSanh, &soDoiCho);
    end = clock();
    thoiGian = (double)(end - start) / CLOCKS_PER_SEC;
    printf("| Bubble Sort    | %-13.6f | %-13lld | %-14lld |\n", thoiGian, soSanh, soDoiCho);

    // 4. Quicksort
    copyMang(mangGoc, mangCopy, n);
    soSanh = 0;
    soDoiCho = 0 ;
    start = clock();
    quickSort(mangCopy, 0, n - 1, &soSanh, &soDoiCho);
    end = clock();
    thoiGian = (double)(end - start) / CLOCKS_PER_SEC;
    printf("| Quicksort      | %-13.6f | %-13lld | %-14lld |\n", thoiGian, soSanh, soDoiCho);

    printf("+----------------+---------------+---------------+----------------+\n");

    free(mangGoc);
    free(mangCopy);
    return 0;
}