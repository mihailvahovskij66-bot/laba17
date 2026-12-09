#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
void swap(int* a, int* b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}
void sc(int* a, int n)
{
    for (int i = 0; i < n; i++)
        scanf("%d", &a[i]);
}
void pr(int* a, int n)
{
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
}
void copy_array(int* a, int* b, int n)
{
    for (int i = 0; i < n; i++)
        b[i] = a[i];
}
void sort_bubble(int* a, int n)
{
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - 1 - i; j++)
            if (a[j] > a[j + 1])
                swap(&a[j], &a[j + 1]);
}
void sort_kokteil(int* a, int n)
{
    int left = 0;
    int right = n - 1;
    while (left < right)
    {
        for (int i = left; i < right; i++)
            if (a[i] > a[i + 1])
                swap(&a[i], &a[i + 1]);
        right--;
        for (int i = right; i > left; i--)
            if (a[i - 1] > a[i])
                swap(&a[i - 1], &a[i]);
        left++;
    }
}
void sort_select(int* a, int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int min = i;
        for (int j = i + 1; j < n; j++)
            if (a[j] < a[min])
                min = j;
        swap(&a[i], &a[min]);
    }
}
void sort_insert(int* a, int n)
{
    for (int i = 1; i < n; i++)
    {
        int x = a[i];
        int j = i - 1;
        while (j >= 0 && a[j] > x)
        {
            a[j + 1] = a[j];
            j--;
        }
        a[j + 1] = x;
    }
}
int main(void)
{
    setlocale(LC_ALL, "Russian");
    int n;
    printf("Введите размер массива: ");
    if (scanf("%d", &n) != 1 || n < 1)
        return 0;
    int* a = malloc(n * sizeof(int));
    int* b = malloc(n * sizeof(int));
    if (a == NULL || b == NULL)
    {
        printf("Ошибка выделения памяти.\n");
        free(a);
        free(b);
        return 0;
    }
    printf("Введите элементы массива:\n");
    sc(a, n);
    printf("Исходный массив:\n");
    pr(a, n);
    copy_array(a, b, n);
    sort_bubble(b, n);
    printf("Пузырьковая сортировка:\n");
    pr(b, n);
    copy_array(a, b, n);
    sort_kokteil(b, n);
    printf("Шейкерная сортировка:\n");
    pr(b, n);
    copy_array(a, b, n);
    sort_select(b, n);
    printf("Сортировка выбором:\n");
    pr(b, n);
    copy_array(a, b, n);
    sort_insert(b, n);
    printf("Сортировка вставками:\n");
    pr(b, n);
    free(a);
    free(b);
    return 0;
}