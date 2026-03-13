//#include <iostream>
//#include <Windows.h>
//#include <string.h>
//#define MAX_LOGS 1000
//#define MAX_TEXT 128
//#define MESSAGE "Банан", "не банан", "яблоко", "киви", "гранат"
//using namespace std;
////структура записи журнала событий
//struct LogRecord {
//	DWORD threadId; //идентификатор потока, который создает запись
//	int prioruty; //приориет потока который создает запись
//	DWORD tick; //количество миллисекунд с момента запуска системы
//
//	char message[MAX_TEXT];//сообщение
//};
//
//struct LogBuffer {
//	LogRecord records[MAX_LOGS];//записи лога 
//	LONG index; //следующий свободный индекс
//};
//LogBuffer lb;
//bool run = true;
//void Random(int min, int max) {
//	int rnd = min + rand() % (max - min + 1);
//	Sleep(rnd);
//}
//DWORD WINAPI Logger(LPVOID param) {
//	int index = (int)param;
//	while (run) {
//		//запись сообщения
//		const char* messages[] = { MESSAGE };
//		LONG currentIndex = lb.index;
//		//проверка превышения лимита
//		if (currentIndex >= MAX_LOGS) {
//			break;
//		}
//		//записывает
//		LogRecord record;
//		record.threadId = GetCurrentThreadId();
//		record.prioruty = index;
//		record.tick = GetTickCount();
//		int msgIndex = (index - 1) % 5;
//		strcpy_s(record.message, sizeof(record.message), messages[msgIndex]);
//		lb.records[currentIndex] = record;
//		//увеличивает индекс
//		lb.index = currentIndex + 1;
//		//выполнение на перио 10-1000мс
//		Random(10, 1000);
//	}
//	return 0;
//}
//DWORD WINAPI Nabludatel(LPVOID param) {
//	while (run) {
//		LONG currentIndex = lb.index;
//		int start;
//		if (currentIndex > 5) {
//			start = currentIndex - 5;  // последние 5 записей
//		}
//		else {
//			start = 0;  // все записи
//		}
//		//последние 5 записей
//		for (int i = start; i < currentIndex; i++) {
//			cout << "[" << i << "] ";
//			cout << "Поток: " << lb.records[i].threadId;
//			cout << " Приоритет: " << lb.records[i].prioruty;
//			cout << " Сообщение: " << lb.records[i].message << endl;
//		}
//		Sleep(100);
//		system("cls");
//	}
//	return 0;
//}
//int main()
//{
//	setlocale(LC_ALL, "rus");
//	srand(time(NULL));
//	lb.index = 0;
//
//	HANDLE hThreads[4];
//	DWORD IDThreads[4];
//
//	 hThreads[0] = CreateThread(NULL, 0, Logger, (LPVOID)1, 0, &IDThreads[0]);
//    hThreads[1] = CreateThread(NULL, 0, Logger, (LPVOID)2, 0, &IDThreads[1]);
//    hThreads[2] = CreateThread(NULL, 0, Logger, (LPVOID)3, 0, &IDThreads[2]);
//    hThreads[3] = CreateThread(NULL, 0, Nabludatel, NULL, 0, &IDThreads[3]);
//
//
//	if (hThreads[0] == NULL || hThreads[1] == NULL || hThreads[2] == NULL)
//		return GetLastError();
//
//	SetThreadPriority(hThreads[0], THREAD_PRIORITY_LOWEST);
//	SetThreadPriority(hThreads[1], THREAD_PRIORITY_BELOW_NORMAL);
//	SetThreadPriority(hThreads[2], THREAD_PRIORITY_HIGHEST);
//	SetThreadPriority(hThreads[3], THREAD_PRIORITY_LOWEST);
//
//	Sleep(10000);
//	run = false;
//	WaitForMultipleObjects(4, hThreads, TRUE, INFINITE);
//	for (int i = 0; i < 4; i++) {
//		CloseHandle(hThreads[i]);
//	}
//
//	cout << endl << "Программа завершена." << endl;
//	cout << "Всего записей создано: " << lb.index << endl;
//
//	return 0;
//}

#include <iostream>
#include <Windows.h>
#include <string.h>
#include <ctime>

#define MAX_LOGS 1000
#define MAX_TEXT 128
#define MESSAGE "Банан", "не банан", "яблоко", "киви", "гранат"

using namespace std;

//структура записи журнала событий
struct LogRecord {
	DWORD threadId; //идентификатор потока, который создает запись
	int prioruty; //приориет потока который создает запись
	DWORD tick; //количество миллисекунд с момента запуска системы

	char message[MAX_TEXT];//сообщение
};

struct LogBuffer {
	LogRecord records[MAX_LOGS];//записи лога 
	LONG index; //следующий свободный индекс
    CRITICAL_SECTION cs;
};
LogBuffer lb;
bool run = true;
void Random(int min, int max) {
	int rnd = min + rand() % (max - min + 1);
	Sleep(rnd);
}

DWORD WINAPI Logger(LPVOID param) {
    int index = (int)param;
    const char* messages[] = { MESSAGE };

    while (run) {
        // Входим в критическую секцию
        EnterCriticalSection(&lb.cs);

        // Проверка лимита
        if (lb.index >= MAX_LOGS) {
            LeaveCriticalSection(&lb.cs);
            break;
        }

        LONG currentIndex = lb.index;

        // Создаем запись
        LogRecord record;
        record.threadId = GetCurrentThreadId();
        record.prioruty = index;
        record.tick = GetTickCount();

        int msgIndex = (index - 1) % 5;
        strcpy_s(record.message, sizeof(record.message), messages[msgIndex]);

        // Записываем в буфер
        lb.records[currentIndex] = record;
        lb.index = currentIndex + 1;

        // Выходим из критической секции
        LeaveCriticalSection(&lb.cs);

        // Случайная задержка
        Random(10, 1000);
    }
    return 0;
}

DWORD WINAPI Nabludatel(LPVOID param) {
    while (run) {
        EnterCriticalSection(&lb.cs);

        LONG currentIndex = lb.index;

        system("cls");

        int start;
        if (currentIndex > 5) {
            start = currentIndex - 5;
        }
        else {
            start = 0;
        }

        //последние 5 записей
		for (int i = start; i < currentIndex; i++) {
			cout << "[" << i << "] ";
			cout << "Поток: " << lb.records[i].threadId;
			cout << " Приоритет: " << lb.records[i].prioruty;
			cout << " Сообщение: " << lb.records[i].message << endl;
		}
        LeaveCriticalSection(&lb.cs);

        Sleep(100);
    }
    return 0;
}

int main() {
    setlocale(LC_ALL, "rus");
    srand((unsigned int)time(NULL));

    lb.index = 0;
    InitializeCriticalSection(&lb.cs);

    HANDLE hThreads[4];
    DWORD IDThreads[4];

    hThreads[0] = CreateThread(NULL, 0, Logger, (LPVOID)1, 0, &IDThreads[0]);
    hThreads[1] = CreateThread(NULL, 0, Logger, (LPVOID)2, 0, &IDThreads[1]);
    hThreads[2] = CreateThread(NULL, 0, Logger, (LPVOID)3, 0, &IDThreads[2]);
    hThreads[3] = CreateThread(NULL, 0, Nabludatel, NULL, 0, &IDThreads[3]);

    if (hThreads[0] == NULL || hThreads[1] == NULL ||
        hThreads[2] == NULL || hThreads[3] == NULL) {
        cout << "Ошибка создания потока: " << GetLastError() << endl;
        DeleteCriticalSection(&lb.cs);
        return 1;
    }

    // приоритеты
    SetThreadPriority(hThreads[0], THREAD_PRIORITY_HIGHEST);
    SetThreadPriority(hThreads[1], THREAD_PRIORITY_NORMAL);
    SetThreadPriority(hThreads[2], THREAD_PRIORITY_BELOW_NORMAL);
    SetThreadPriority(hThreads[3], THREAD_PRIORITY_LOWEST);
    Sleep(10000);
    run = false;
    WaitForMultipleObjects(4, hThreads, TRUE, INFINITE);
    for (int i = 0; i < 4; i++) {
        CloseHandle(hThreads[i]);
    }
    cout << endl << "Программа завершена." << endl;
    cout << "Всего записей создано: " << lb.index << endl;

    return 0;
}