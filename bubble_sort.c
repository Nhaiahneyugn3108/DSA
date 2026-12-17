#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void hoanVi(int *x, int *y) {
    int temp = *x;
    *x = *y;
    *y = temp;
}

// 1. Bubble sort thuong (khong co co ngat som)
void bubbleSortPlain(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                hoanVi(&a[j], &a[j + 1]);
            }
        }
    }
}

// 2. Bubble sort co bien co swapped de thoat som

void bubbleSortEarlyExit(int a[], int n) {
    int swapped;
    for (int i = 0; i < n - 1; i++) {
        swapped = 0;
        for (int j = 0; j < n - i - 1; j++) {
            if (a[j] > a[j + 1]) {
                hoanVi(&a[j], &a[j + 1]);
                swapped = 1;
            }
        }
        if (swapped == 0) {
            break;
        }
    }
}

void taoMangNgauNhien(int a[], int n) {
    for (int i = 0; i < n; i++) {
        a[i] = rand() % 10000;
    }
}

void taoMangTangDan(int a[], int n) {
    for (int i = 0; i < n; i++) {
        a[i] = i + 1;
    }
}

void taoMangGiamDan(int a[], int n){
    for (int i = 0; i < n; i++) {
        a[i] = n - i;
    }

}

void copyMang(int nguon[], int dich[], int n) {
    for (int i = 0; i < n; i++) {
        dich[i] = nguon[i];
    }
}

void inMang(int a[], int n){
    for (int i = 0; i < n; i++) {
        printf("%d ", a[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));

    // Test tren mang nho (n = 10) voi 3 truong hop
    int n_test = 10;
    int arrGoc[10], arr1[10], arr2[10];

    printf("=== KIEM TRA TREN MANG NHO (n = 10) ===\n\n");

    // 1. Mang ngau nhien
    taoMangNgauNhien(arrGoc, n_test);
    copyMang(arrGoc, arr1, n_test);
    copyMang(arrGoc, arr2, n_test);
    printf("1. Mang ngau nhien ban dau: ");
    inMang(arrGoc, n_test);
    bubbleSortPlain(arr1, n_test);
    bubbleSortEarlyExit(arr2, n_test);
    printf("   -> Plain sort:      "); inMang(arr1, n_test);
    printf("   -> Early-exit sort: "); inMang(arr2, n_test);

    // 2. Mang da sap xep
    taoMangTangDan(arrGoc, n_test);
    copyMang(arrGoc, arr1, n_test);
    copyMang(arrGoc, arr2, n_test);
    printf("\n2. Mang da sap xep ban dau: ");
    inMang(arrGoc, n_test);
    bubbleSortPlain(arr1, n_test);
    bubbleSortEarlyExit(arr2, n_test);
    printf("   -> Plain sort:      "); inMang(arr1, n_test);
    printf("   -> Early-exit sort: "); inMang(arr2, n_test);

    // 3. Mang sap xep nguoc
    taoMangGiamDan(arrGoc, n_test);
    copyMang(arrGoc, arr1, n_test);
    copyMang(arrGoc, arr2, n_test);
    printf("\n3. Mang nguoc ban dau:      ");
    inMang(arrGoc, n_test);
    bubbleSortPlain(arr1, n_test);
    bubbleSortEarlyExit(arr2, n_test);
    printf("   -> Plain sort:      "); inMang(arr1, n_test);
    printf("   -> Early-exit sort: "); inMang(arr2, n_test);

    // Do thoi gian voi n = 20,000
    int n = 20000;
    int *goc = (int *)malloc(n * sizeof(int));
    int *temp1 = (int *)malloc(n * sizeof(int));
    int *temp2 = (int *)malloc(n * sizeof(int));

    if (goc == NULL || temp1 == NULL || temp2 == NULL) {
        printf("Khong du bo nho!\n");
        return 1;
    }

    clock_t start, end;
    double timePlain, timeEarly;

    printf("\n=== KET QUA DO THOI GIAN (n = %d) ===\n", n);
    printf("+----------------------+------------------+------------------+\n");
    printf("| Truong hop mang      | Plain Sort (s)   | Early-Exit (s)   |\n");
    printf("+----------------------+------------------+------------------+\n");

    // Mang ngau nhien
    taoMangNgauNhien(goc, n);
    copyMang(goc, temp1, n);
    copyMang(goc, temp2, n);


    start = clock();
    bubbleSortPlain(temp1, n);
    end = clock();
    timePlain = (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();
    bubbleSortEarlyExit(temp2, n);
    end = clock();
    timeEarly = (double)(end - start) / CLOCKS_PER_SEC;
    printf("| Ngau nhien (Random)  | %-16.6f | %-16.6f |\n", timePlain, timeEarly) ;

    // Mang da sap xep
    taoMangTangDan(goc, n);
    copyMang(goc, temp1, n);
    copyMang(goc, temp2, n);

    start = clock();
    bubbleSortPlain(temp1, n);
    end = clock();
    timePlain = (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();
    bubbleSortEarlyExit(temp2, n);
    end = clock();
    timeEarly = (double)(end - start) / CLOCKS_PER_SEC;
    printf("| Da sap xep (Sorted)  | %-16.6f | %-16.6f |\n", timePlain, timeEarly);

    // Mang sap xep nguoc
    taoMangGiamDan(goc, n);
    copyMang(goc, temp1, n);
    copyMang(goc, temp2, n);

    start = clock();
    bubbleSortPlain(temp1, n);
    end = clock();
    timePlain = (double)(end - start) / CLOCKS_PER_SEC;

    start = clock();
    bubbleSortEarlyExit(temp2, n);
    end = clock();
    timeEarly = (double)(end - start) / CLOCKS_PER_SEC;
    printf("| Nguoc (Reverse)      | %-16.6f | %-16.6f |\n", timePlain, timeEarly);

    printf("+----------------------+------------------+------------------+\n");

    free(goc);
    free(temp1);
    free(temp2);

    return 0;
}