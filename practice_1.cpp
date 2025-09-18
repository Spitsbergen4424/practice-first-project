#include <iostream>

using namespace std;

void outputSizeOfType()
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

	int intValue = 63;
        union 
        {
            int floatTool;
            float floatValue = -127.56;
        };
        union 
        {
            long long int doubleTool;
            double doubleValue = 0.1111119;
        };

        unsigned int order32 = 32;
        unsigned int order64 = 64;
        unsigned int mask;
        unsigned long long int mask64;

    while (true)
    {
        

        cout << "Целый тип данных. Двоичное представлние числа = " << intValue << "   ";
        mask = 1; 
        mask <<= (order32 - 1);
	    for (int i = 1; i <= order32; i++)
	    {
		    putchar(intValue & mask ? '1' : '0'); 
		    mask >>= 1;
		    if (i % 8 == 0)
		    {
			    cout << (' ');
		    }
		    if (i % order32 - 1 == 0)
		    {
			    cout << (' ');
		    }
        }
        cout << '\n';

        cout << "Тип данных float. Двоичное представлние числа = " << floatValue << "   ";
        mask = 1;
        mask <<= (order32 - 1);
        for (int i = 1; i <= order32; i++)
        {
            putchar (floatTool & mask ? '1' : '0');
            mask >>= 1;
            if (i == 9)
            {
                cout << ' ';
            }
            if (i % order32 -1 == 0)
            {
                cout << ' ';
            }
        }
        cout << '\n';
        
        cout << "Тип данных double. Двоичное представлние числа = " << doubleValue << "   ";
        mask64 = 1;
        mask64 <<= (order64 - 1);
        for (int i = 1; i <= order64; i++)
        {
            putchar (doubleTool & mask64 ? '1' : '0');
            mask64 >>= 1;
            if (i == 12)
            {
                cout << ' ';
            }
            if (i % order64 - 1 == 0)
            {
                cout << ' ';
            }
        }
        cout << '\n';

        cout << "Какую операцию хотите сделать? \n\
        1) Изменить бит в числе типа int\n\
        2) Изменить бит в числе типа float\n\
        3) Изменить бит в числе типа double" << '\n';
        
        short choise; cin >> choise;
        int changeBit; 
        int changeValue;
        int resolt;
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
                
                mask = 1; mask <<= (changeBit - 1);
                resolt = intValue & mask;
                if (resolt  == 0)
                {
                    if (changeValue == 1)
                    {
                        intValue |= mask;
                    }
                }
                else
                {
                    if (changeValue == 0)
                    {
                        intValue &= ~mask;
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

                mask = 1; mask <<= (changeBit - 1);
                resolt = floatTool & mask;
                if (resolt  == 0)
                {
                    if (changeValue == 1)
                    {
                        floatTool |= mask;
                    }
                }
                else
                {
                    if (changeValue == 0)
                    {
                        floatTool &= ~mask;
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
                
                mask64 = 1; mask64 <<= (changeBit - 1);
                resolt = doubleTool & mask64;
                if (resolt  == 0)
                {
                    if (changeValue == 1)
                    {
                        doubleTool |= mask64;
                    }
                }
                else
                {
                    if (changeValue == 0)
                    {
                        doubleTool &= ~mask64;
                    }
                }
                break;

            default: "Такого выбора нету";
        }
    }

	return 0;
}