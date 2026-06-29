#include <algorithm>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <iostream>
#include <limits>
#include <clocale>
#include <string>

#ifdef _WIN32
#include <conio.h>
#include <io.h>
#else
#include <termios.h>
#include <unistd.h>
#endif

#include <vector>

using namespace std;
using namespace std::chrono;

void selectionSortUp(vector<int>& arr, long long& comp_count, long long& swap_count)
{
    int n = static_cast<int>(arr.size());

    for (int i = 0; i < n - 1; i++)
    {
        int min_index = i;

        for (int j = i + 1; j < n; j++)
        {
            comp_count++;
            if (arr[j] < arr[min_index])
            {
                min_index = j;
            }
        }

        if (min_index != i)
        {
            swap(arr[i], arr[min_index]);
            swap_count++;
        }
    }
}

void selectionSortDown(vector<int>& arr, long long& comp_count, long long& swap_count)
{
    int n = static_cast<int>(arr.size());

    for (int i = 0; i < n - 1; i++)
    {
        int max_index = i;

        for (int j = i + 1; j < n; j++)
        {
            comp_count++;
            if (arr[j] > arr[max_index])
            {
                max_index = j;
            }
        }

        if (max_index != i)
        {
            swap(arr[i], arr[max_index]);
            swap_count++;
        }
    }
}

void clearScreen()
{
    cout << "\033[2J\033[H";
}

void waitForEnter()
{
    string line;
    cout << "\nНажмите Enter, чтобы продолжить...";
    getline(cin, line);
}

char readKey()
{
#ifdef _WIN32
    if (!_isatty(_fileno(stdin)))
    {
        char key = '\0';
        if (!cin.get(key))
        {
            return '\0';
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return key;
    }

    return static_cast<char>(_getch());
#else
    termios old_termios{};

    if (tcgetattr(STDIN_FILENO, &old_termios) != 0)
    {
        char key = '\0';
        if (!cin.get(key))
        {
            return '\0';
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return key;
    }

    termios new_termios = old_termios;
    new_termios.c_lflag &= static_cast<unsigned int>(~(ICANON | ECHO));
    tcsetattr(STDIN_FILENO, TCSANOW, &new_termios);

    char key = '\0';
    if (read(STDIN_FILENO, &key, 1) != 1)
    {
        key = '\0';
    }

    tcsetattr(STDIN_FILENO, TCSANOW, &old_termios);
    tcflush(STDIN_FILENO, TCIFLUSH);
    return key;
#endif
}

bool readPositiveSize(int& size)
{
    cin >> size;


    if (!cin || size <= 0)
    {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Размер должен быть положительным числом!\n";
        return false;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return true;
}

int main()
{
    setlocale(LC_ALL, "");
    srand(static_cast<unsigned int>(time(nullptr)));

    vector<int> arr;
    int size = 0;
    char user_choice;

    while (true)
    {
        clearScreen();
        cout << "+============== СОРТИРОВКА ==============+\n";
        cout << "1. Случайные числа [по возрастанию]\n";
        cout << "2. Случайные числа [по убыванию]\n";
        cout << "3. Прочитать данные из файла\n";
        cout << "4. Ввести данные с консоли\n";
        cout << "ESC - Выход из программы\n";
        cout << "+========================================+\n";
        cout << "Ваш выбор: " << flush;

        user_choice = readKey();
        cout << "\n";

        if (user_choice == 27 || user_choice == '\0')
        {
            cout << "\nВыход из программы...\n";
            break;
        }

        if (user_choice != '1' && user_choice != '2' && user_choice != '3' && user_choice != '4')
        {
            cout << "\nНеверный выбор! Допустимые варианты: 1, 2, 3, 4 или ESC.\n";
            waitForEnter();
            continue;
        }

        clearScreen();
        arr.clear();

        if (user_choice == '1' || user_choice == '2')
        {
            cout << "Введите размер массива: ";
            if (!readPositiveSize(size))
            {
                waitForEnter();
                continue;
            }

            arr.resize(size);
            for (int i = 0; i < size; i++)
            {
                arr[i] = rand() % 10001 - 5000;
            }
        }
        else if (user_choice == '3')
        {
            string filename;
            cout << "Введите имя файла: ";
            getline(cin, filename);

            if (filename.empty())
            {
                filename = "input.txt";
            }

            ifstream in_file(filename);
            if (!in_file)
            {
                cout << "Ошибка! Не удалось открыть файл " << filename << "\n";
                waitForEnter();
                continue;
            }

            int num;
            while (in_file >> num)
            {
                arr.push_back(num);
            }

            if (arr.empty())
            {
                cout << "Ошибка! Файл пуст или содержит некорректные данные\n";
                waitForEnter();
                continue;
            }

            cout << "Успешно прочитано " << arr.size() << " чисел из файла\n";
        }
        else if (user_choice == '4')
        {
            cout << "Введите количество элементов: ";
            if (!readPositiveSize(size))
            {
                waitForEnter();
                continue;
            }

            cout << "Введите " << size << " чисел через пробел или Enter:\n";
            arr.resize(size);

            bool input_error = false;
            for (int i = 0; i < size; i++)
            {
                if (!(cin >> arr[i]))
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Ошибка! Введено некорректное значение\n";
                    input_error = true;
                    break;
                }
            }

            if (!input_error)
            {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            if (input_error)
            {
                arr.clear();
                waitForEnter();
                continue;
            }
        }

        ofstream input_file("input.txt");
        for (int num : arr)
        {
            input_file << num << " ";
        }
        input_file.close();

        cout << "Исходный массив сохранен в input.txt\n";

        long long comparisons = 0;
        long long swaps = 0;
        auto start_time = high_resolution_clock::now();

        if (user_choice == '1' || user_choice == '3' || user_choice == '4')
        {
            selectionSortUp(arr, comparisons, swaps);
            cout << "Сортировка по возрастанию\n";
        }
        else
        {
            selectionSortDown(arr, comparisons, swaps);
            cout << "Сортировка по убыванию\n";
        }

        auto end_time = high_resolution_clock::now();
        auto duration = duration_cast<milliseconds>(end_time - start_time);

        ofstream output_file("output.txt");
        for (int num : arr)
        {
            output_file << num << " ";
        }
        output_file.close();

        cout << "Результат сортировки сохранен в output.txt\n\n";
        cout << "----- РЕЗУЛЬТАТЫ -----\n";
        cout << "Размер массива: " << arr.size() << " элементов\n";
        cout << "Затраченное время: " << duration.count() << " мс\n";
        cout << "Количество сравнений: " << comparisons << "\n";
        cout << "Количество перестановок: " << swaps << "\n";

        waitForEnter();
    }

    return 0;
}