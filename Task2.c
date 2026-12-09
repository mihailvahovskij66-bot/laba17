#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>
void swap(int* a, int* b)
{
    int tmp = *a;
    *a = *b;
    *b = tmp;
}
int* full_array(int* a, int n)
{
    for (int i = 0; i < n; i++)
        a[i] = i;
    for (int i = n - 1; i > 0; i--)
    {
        int j = rand() % (i + 1);
        swap(&a[i], &a[j]);
    }
    return a;
}
int put_array(int* a, int n)
{
    for (int i = 0; i < n; i++)
        printf("%d ", a[i]);
    printf("\n");
    return n;
}
void copy_array(int* a, int* b, int n)
{
    for (int i = 0; i < n; i++)
        b[i] = a[i];
}
int is_sorted(int* a, int n)
{
    for (int i = 1; i < n; i++)
        if (a[i - 1] > a[i])
            return 0;
    return 1;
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
    int left = 0, right = n - 1;
    while (left < right)
    {
        int changed = 0;
        for (int i = left; i < right; i++)
            if (a[i] > a[i + 1])
            {
                swap(&a[i], &a[i + 1]);
                changed = 1;
            }
        if (changed == 0)
            break;
        right--;
        changed = 0;
        for (int i = right; i > left; i--)
            if (a[i - 1] > a[i])
            {
                swap(&a[i - 1], &a[i]);
                changed = 1;
            }
        if (changed == 0)
            break;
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
void prepare_array(int* a, int n, int type)
{
    if (type == 0)
    {
        full_array(a, n);
        return;
    }
    for (int i = 0; i < n; i++)
        a[i] = i;
    if (type == 1)
    {
        int k = n / 4;
        int shift = rand() % (k - 1) + 1;
        for (int i = 0; i < k; i++)
            a[i] = (i + shift) % k;
    }
    else if (type == 2)
    {
        for (int i = 0; i < n; i++)
            a[i] = n - 1 - i;
    }
    else
    {
        for (int left = 0; left < n; left = left + 6)
        {
            int right = left + 5;
            if (right >= n)
                right = n - 1;
            for (int i = right; i > left; i--)
            {
                int j = left + rand() % (i - left + 1);
                swap(&a[i], &a[j]);
            }
        }
    }
}
int main(void)
{
    setlocale(LC_ALL, "Russian");
    srand((unsigned)time(NULL));
    int n;
    printf("Введите размер: 100, 1000 или 10000: ");
    if (scanf("%d", &n) != 1)
        return 0;
    if (n != 100 && n != 1000 && n != 10000)
        return 0;
    int repeats = 50;
    if (n == 10000)
        repeats = 10;
    int* a = malloc(n * sizeof(int));
    int* b = malloc(n * sizeof(int));
    if (a == NULL || b == NULL)
    {
        printf("Ошибка выделения памяти.\n");
        free(a);
        free(b);
        return 1;
    }
    const char* names[4] = { "Выбором", "Пузырьковая", "Шейкерная", "Вставками" };
    const char* types[4] = { "Случайный", "75% на своих местах", "Обратный", "Почти отсортированный" };
    printf("Запусков каждого теста: %d\n", repeats);
    printf("Скорость указана относительно сортировки выбором.\n");
    for (int type = 0; type < 4; type++)
    {
        double seconds[4] = { 0 };
        for (int run = 0; run < repeats; run++)
        {
            prepare_array(a, n, type);
            for (int algorithm = 0; algorithm < 4; algorithm++)
            {
                copy_array(a, b, n);
                clock_t t;
                if (algorithm == 0)
                {
                    t = clock();
                    sort_select(b, n);
                }
                else if (algorithm == 1)
                {
                    t = clock();
                    sort_bubble(b, n);
                }
                else if (algorithm == 2)
                {
                    t = clock();
                    sort_kokteil(b, n);
                }
                else
                {
                    t = clock();
                    sort_insert(b, n);
                }
                seconds[algorithm] += (double)(clock() - t) / CLOCKS_PER_SEC;
                if (is_sorted(b, n) == 0)
                {
                    printf("Ошибка сортировки.\n");
                    free(a);
                    free(b);
                    return 1;
                }
            }
        }
        printf("\nТип данных: %s\n", types[type]);
        printf("%-16s %12s %12s\n", "Алгоритм", "Среднее, с", "Скорость");
        for (int algorithm = 0; algorithm < 4; algorithm++)
        {
            printf("%-16s %12.8f ", names[algorithm], seconds[algorithm] / repeats);
            if (seconds[0] > 0 && seconds[algorithm] > 0)
                printf("%12.2f\n", seconds[0] / seconds[algorithm]);
            else
                printf("%12s\n", "-");
        }
        if (n == 100)
        {
            printf("Пример исходного массива:\n");
            put_array(a, n);
            printf("После сортировки:\n");
            put_array(b, n);
        }
    }
    free(a);
    free(b);
    return 0;
}