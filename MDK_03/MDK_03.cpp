#include <iostream>
#include <Windows.h>

using namespace std;

int arr[10];
CRITICAL_SECTION cs;

DWORD WINAPI NegativesToZeros(LPVOID p) { // Функция перевода отрицательных чисел в нули
    EnterCriticalSection(&cs);
    for (int i = 0; i < 10; i++) {
        if (arr[i] < 0)
            arr[i] = 0;
    }
    LeaveCriticalSection(&cs);

    return 0;
}

DWORD WINAPI EvenToNegativeTwoHundred(LPVOID p) // Функция перевода четных чисел в -200
{
    EnterCriticalSection(&cs);
    for (int i = 0; i < 10; i++) {
        if (arr[i] % 2 == 0)
            arr[i] = -200;
    }
    LeaveCriticalSection(&cs);

    return 0;
}

int main()
{
    setlocale(0, "ru");
    srand(time(NULL));

    InitializeCriticalSection(&cs);

    for (int i = 0; i < 10; i++) { // Заполнение массива случайными числами
        Sleep(15);
        arr[i] = rand() % 301 - 150;
    }

    cout << "Изначальный массив: ";
    
    for (int i = 0; i < 10; i++) // Вывод массива
        cout << arr[i] << " ";

    HANDLE hFirstThread = CreateThread(NULL, NULL, NegativesToZeros, NULL, FALSE, NULL);
    HANDLE hSecondThread = CreateThread(NULL, NULL, EvenToNegativeTwoHundred, NULL, FALSE, NULL);

    WaitForSingleObject(hFirstThread, INFINITE);
    WaitForSingleObject(hSecondThread, INFINITE);

    cout << "\n\nНовый массив: ";

    for (int i = 0; i < 10; i++) // Вывод нового массива
        cout << arr[i] << " ";

    cout << endl;

    CloseHandle(hFirstThread);
    CloseHandle(hSecondThread);

    return 0;
}
