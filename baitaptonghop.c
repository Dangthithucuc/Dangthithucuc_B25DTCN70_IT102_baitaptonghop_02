#include <stdio.h>
#include <stdbool.h>

#define MAX 100


void inputArray(int a[], int *n) {
    do {
        printf("Nhap so phan tu (n <= 100): ");
        scanf("%d", n);
    } while (*n <= 0 || *n > MAX);

    for (int i = 0; i < *n; i++) {
        printf("a[%d] = ", i);
        scanf("%d", &a[i]);
    }
}

void printArray(int a[], int n) {
    printf("Mang hien tai: ");
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}

void sumAvg(int a[], int n) {
    int sum = 0;
    for (int i = 0; i < n; i++)
        sum += a[i];
    printf("Tong = %d\n", sum);
    printf("Trung binh cong = %.2f\n", (float)sum / n);
}


void bubbleSort(int a[], int n) {
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (a[j] > a[j + 1]) {
                int temp = a[j];
                a[j] = a[j + 1];
                a[j + 1] = temp;
            }
}

void selectionSortDesc(int a[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int maxIndex = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] > a[maxIndex])
                maxIndex = j;
        int temp = a[i];
        a[i] = a[maxIndex];
        a[maxIndex] = temp;
    }
}

void insertionSort(int a[], int n) {
    for (int i = 1; i < n; i++) {
        int key = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > key) {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = key;
    }
}


int linearSearch(int a[], int n, int x) {
    for (int i = 0; i < n; i++)
        if (a[i] == x)
            return i;
    return -1;
}

int binarySearch(int a[], int n, int x) {
    int left = 0, right = n - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        if (a[mid] == x) return mid;
        else if (a[mid] < x) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}


void deleteByIndex(int a[], int *n, int index) {
    if (index < 0 || index >= *n) {
        printf("Chi so khong hop le!\n");
        return;
    }
    for (int i = index; i < *n - 1; i++)
        a[i] = a[i + 1];
    (*n)--;
}

void insertAt(int a[], int *n, int index, int value) {
    if (*n >= MAX) {
        printf("Mang da day!\n");
        return;
    }
    if (index < 0 || index > *n) {
        printf("Chi so khong hop le!\n");
        return;
    }
    for (int i = *n; i > index; i--)
        a[i] = a[i - 1];
    a[index] = value;
    (*n)++;
}

void deleteByValue(int a[], int *n, int value) {
    int i = 0;
    while (i < *n) {
        if (a[i] == value) {
            deleteByIndex(a, n, i);
        } else {
            i++;
        }
    }
}


int main() {
    int a[MAX], n = 0, choice, x, index;
    char cont;
    bool sorted = false;

    do {
        printf("\n===== MENU =====\n");
        printf("1. Nhap mang\n");
        printf("2. In mang\n");
        printf("3. Tong & trung binh cong\n");
        printf("4. Sap xep mang\n");
        printf("5. Tim kiem phan tu\n");
        printf("6. Xoa phan tu theo chi so\n");
        printf("7. Chen phan tu\n");
        printf("8. Xoa phan tu theo gia tri\n");
        printf("9. Thoat\n");
        printf("Chon chuc nang: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            inputArray(a, &n);
            sorted = false;
            break;
        case 2:
            printArray(a, n);
            break;
        case 3:
            sumAvg(a, n);
            break;
        case 4:
            printf("a. Bubble Sort tang dan\n");
            printf("b. Selection Sort giam dan\n");
            printf("c. Insertion Sort tang dan\n");
            char opt;
            scanf(" %c", &opt);
            if (opt == 'a') bubbleSort(a, n);
            else if (opt == 'b') selectionSortDesc(a, n);
            else if (opt == 'c') insertionSort(a, n);
            else printf("Lua chon khong hop le!\n");
            sorted = true;
            printArray(a, n);
            break;
        case 5:
            printf("Nhap gia tri can tim: ");
            scanf("%d", &x);
            int pos;
            if (sorted)
                pos = binarySearch(a, n, x);
            else
                pos = linearSearch(a, n, x);
            if (pos != -1)
                printf("Tim thay tai vi tri %d\n", pos);
            else
                printf("Khong tim thay!\n");
            break;
        case 6:
            printf("Nhap chi so can xoa: ");
            scanf("%d", &index);
            deleteByIndex(a, &n, index);
            break;
        case 7:
            printf("Nhap chi so chen: ");
            scanf("%d", &index);
            printf("Nhap gia tri: ");
            scanf("%d", &x);
            insertAt(a, &n, index, x);
            break;
        case 8:
            printf("Nhap gia tri can xoa: ");
            scanf("%d", &x);
            deleteByValue(a, &n, x);
            break;
        case 9:
            printf("Thoat chuong trinh!\n");
            return 0;
        default:
            printf("Lua chon khong hop le!\n");
        }

        printf("\nBan co muon tiep tuc? (Y/N): ");
        scanf(" %c", &cont);
    } while (cont == 'Y' || cont == 'y');

    return 0;
}

