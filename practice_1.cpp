#include <iostream>

using namespace std;

void outputSizeOfType() //функция, которая выводит значения в байтах, занимаемые разными типами данных 
{
    cout << "Количество памяти выделяемое на различные типы данных:\n" \
        << "int = " << sizeof(int) << " байт\n" \
        << "short int = " << sizeof(short) << " байт\n" \
        << "long int = " << sizeof(long) << " байт\n" \
        << "float = " << sizeof(float) << " байт\n" \
        << "long long int = " << sizeof(long long int) << " байт\n" \
        << "double = " << sizeof(double) << " байт\n" \
        << "long double = " << sizeof(long double) << " байт\n" \
        << "char = " << sizeof(char) << " байт\n" \
        << "bool = " << sizeof(bool) << " байт\n" << '\n';
}

int main()
{
    outputSizeOfType();

    int maxLenOfMask = 0; //параметр который определят из скольки частей будет состоять маска, одна часть 4 байта (int)

    cout << "Введите число типа int:   ";
	int intValue; cin >> intValue;
    maxLenOfMask = sizeof(intValue) > maxLenOfMask ?  sizeof(intValue) : maxLenOfMask
 
    cout << "Введите число типа float:   ";
    union 
    {
        float floatValue; 
        unsigned int floatTool;
        maxLenOfMask = sizeof(floatValue) > maxLenOfMask ?  sizeof(floatValue) : maxLenOfMask
    };
    cin >> floatValue;

    cout << "Введите число типа double:   ";
    union 
    {
        double doubleValue;
        unsigned int doubleTool[sizeof(doubleValue)];
        maxLenOfMask = sizeof(doubleValue) > maxLenOfMask ?  sizeof(doubleValue) : maxLenOfMask
    };
    cin >> doubleValue;

    unsigned int order32 = 32; 
    unsigned int mask[maxLenOfMask]; //создвние составной маски

    while (true)
    {
        cout << "Целый тип данных. Двоичное представлние числа = " << intValue << "   ";
        mask[0] = 1 << (order32 - 1); // для работы с int нужна только одна часть маски, поэтому первый элемент используется как чило
	    for (int i = 1; i <= order32; i++)
	    {
		    putchar(intValue & mask[0] ? '1' : '0'); 
		    mask[0] >>= 1;
		    if (i % 8 == 0)
		    {
			    cout << (' ');
		    }
		    if (i % order32 == 1)
		    {
			    cout << (' ');
		    }
        }
        cout << '\n';

        cout << "Тип данных float. Двоичное представлние числа = " << floatValue << "   ";
        mask[0] = 1 << (order32 - 1); //анналогично int, mask[0] является обычной переменной 
        for (int i = 1; i <= order32; i++)
        {
            putchar (floatTool & mask[0] ? '1' : '0');
            mask[0] >>= 1;
            if (i == 9)
            {
                cout << ' ';
            }
            if (i % order32 == 1)
            {
                cout << ' ';
            }
        }
        cout << '\n';
        
        cout << "Тип данных double. Двоичное представлние числа = " << doubleValue << "   ";
        for (int j = 1; j >=0; j--)
        {
            mask[0] = 1 << (order32 - 1); //для вывода работать с разными частамми маски не нужно, можно обойтись первым элементом
            for (int i = 1; i <= order32; i++)
            {
                putchar (doubleTool[j] & mask[0] ? '1' : '0');
                mask[0] >>= 1;
                if (i == 12 && j == 1)
                {
                    cout << ' ';
                }
                if (i % order32 == 1 && j == 1)
                {
                    cout << ' ';
                }
            }
        }
        cout << '\n';

        cout << "Какую операцию хотите сделать? \n\
        1) Изменить бит в числе типа int\n\
        2) Изменить бит в числе типа float\n\
        3) Изменить бит в числе типа double\n";
        
        short choise; cin >> choise;
        int changeBit; 
        int changeValue;
        int resolt; // Коствль. Результат побитовой операции обезательно надо куда-то сохранять. Переменная выполняет рольь буфера  
        switch (choise)
        {
            case 1:
                cout << "Какой бит изменить?" << '\n';
                cin >> changeBit; 
                cout << "На какое значение?" << '\n';
                cin >> changeValue;
                if(not((changeValue == 0) || (changeValue == 1)))
                {
                    cout << "Неверное значение\n"; 
                    continue;
                }
                
                mask[0] = 1 << (changeBit - 1);
                resolt = intValue & mask[0]; 
                if (resolt  == 0) 
                {
                    if (changeValue == 1)
                    {
                        intValue |= mask[0];
                    }
                }
                else
                {
                    if (changeValue == 0)
                    {
                        intValue &= ~mask[0];
                    }
                }
                break;
            case 2:
                cout << "Какой бит изменить?" << '\n';
                cin >> changeBit;
                cout << "На какое значение?" << '\n';
                cin >> changeValue;
                if(not((changeValue == 0) || (changeValue == 1)))
                {
                    cout << "Неверное значение\n"; 
                    continue;
                }

                mask[0] = 1 << (changeBit - 1);
                resolt = floatTool & mask[0];
                if (resolt  == 0)
                {
                    if (changeValue == 1)
                    {
                        floatTool |= mask[0];
                    }
                }
                else
                {
                    if (changeValue == 0)
                    {
                        floatTool &= ~mask[0];
                    }
                }
                break;
            case 3:
                cout << "Какой бит изменить?" << '\n';
                cin >> changeBit;
                cout << "На какое значение?" << '\n';
                cin >> changeValue;
                if(not((changeValue == 0) || (changeValue == 1)))
                {
                    cout << "Неверное значение\n"; 
                    continue;
                }
                
                int partOfMask; //интекс элементов маски, нужен для корректного изменения битов.
                if (changeBit % 64 > order32 || changeBit % 64 == 0) //определяется часть числа double, которая записана в памяти на месте второй части маски.
                {                                                     //проблема в том, что это работает только для 8 байтного типа, например для long double придётся переписывать логику
                    partOfMask = 1;
                    mask[partOfMask] = 1 << (changeBit - 32) - 1;
                } 
                else
                {
                    partOfMask = 0;
                    mask[partOfMask] = 1 << changeBit - 1;
                }
                resolt = doubleTool[partOfMask] & mask[partOfMask];
                if (resolt  == 0)
                {
                    if (changeValue == 1)
                    {
                        doubleTool[partOfMask] |= mask[partOfMask];
                    }
                }
                else
                {
                    if (changeValue == 0)
                    {
                        doubleTool[partOfMask] &= ~mask[partOfMask];
                    }
                }
                break;

            default: "Такого выбора нету";
        }
    }

	return 0;
}