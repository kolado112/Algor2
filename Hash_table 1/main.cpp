#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <vector>
#include <algorithm>
#include <optional>

using namespace std;

enum class Methods { linear, quad };

int steps = 0;
int inserted = 0;

// Базовый хеш
// t - размер табл k-элемент
size_t hash_func(int k, int t) {
    return static_cast<size_t>(((k + 13) / 31) % t);
}

// Позиция для i-й попытки по методу method
// i - iteration
size_t prob(size_t base, int i, int t, Methods method) {
    steps++;
    if (method == Methods::quad) {
        // h(k,i) = (h(k) + i^2) % t
        return (base + static_cast<size_t>(i) * static_cast<size_t>(i)) % t;
    } else {
        // h(k,i) = (h(k) + i) % t
        return (base + static_cast<size_t>(i)) % t;
    }
}

// Ищет значение val в таблице mas размера t.
// Сначала базовая ячейка, затем до max_retry квадратичное пробирование,
// затем линейное пробирование. Возвращает индекс, если найден.
std::optional<size_t> locate(const int* mas, int t, int val, int max_retry) {
    size_t base = hash_func(val, t);

    // 0) базовая позиция
    if (mas[base] == val) return base;
    if (mas[base] == 0)   return std::nullopt; // пусто => элемента нет

    // 1) квадратичное пробирование (начинаем с i=1, т.к. i=0 уже проверили)
    for (int i = 1; i <= max_retry; ++i) {
        size_t pos = prob(base, i, t, Methods::quad);
        if (mas[pos] == val) return pos;
        if (mas[pos] == 0)   return std::nullopt; // встретили пустую — дальше смысла нет
    }

    // 2) линейное пробирование (пройдем оставшиеся смещения; i с max_retry+1)
    for (int i = max_retry + 1; i < t; ++i) {
        size_t pos = prob(base, i, t, Methods::linear);
        if (mas[pos] == val) return pos;
        if (mas[pos] == 0)   return std::nullopt;
    }

    // Обошли круг — не нашли
    return std::nullopt;
}

std::optional<size_t> add(int* mas, int t, int val, int max_retry) {
    size_t base = hash_func(val, t);

    // если базовая позиция пуста или помечена -1
    if (mas[base] == 0 || mas[base] == -1) {
        mas[base] = val;
        ++inserted;
        steps++;
        return base;
    }

    // 1) квадратичное пробирование
    for (int i = 1; i <= max_retry; ++i) {
        size_t pos = prob(base, i, t, Methods::quad);
        if (mas[pos] == 0 || mas[pos] == -1) {
            mas[pos] = val;
            ++inserted;
            return pos;
        }
    }

    // 2) линейное пробирование
    for (int i = max_retry + 1; i < t; ++i) {
        size_t pos = prob(base, i, t, Methods::linear);
        if (mas[pos] == 0 || mas[pos] == -1) {
            mas[pos] = val;
            ++inserted;
            return pos;
        }
    }

    cout << "Таблица переполнена — не удалось вставить " << val << "\n";
    return std::nullopt;
}

std::optional<size_t> del(int* mas, int t, int val, int max_retry){
    auto pos = locate(mas, t, val, max_retry);
    if (pos.has_value()) {
        mas[*pos] = -1;
        return pos;
    }
    return std::nullopt;
}



int main() {
    std::srand(static_cast<unsigned int>(std::time(nullptr)));

    const int n = 51;                 // сколько ключей вставляем
    const int max_retry = 30;         // лимит квадратичных попыток
    int t = static_cast<int>(n * 1.5);// размер таблицы

    int mas[t];
    for (size_t i = 0; i < static_cast<size_t>(t); ++i)
        mas[i] = 0;

    vector<int> randomized;
    randomized.reserve(n);
    for (int i = 0; i < n; ++i) {
        int key;
        do {
            key = std::rand() % (999 - 100 + 1) + 100;
        } while (find(randomized.begin(), randomized.end(), key) != randomized.end());
        randomized.push_back(key);
    }


    for (int ins = 0; ins < n; ++ins) {
        int key = randomized[ins];
        cout << key << '\t';
        
        add(mas, t, key, max_retry);
    }

    // a) коэффициент заполнения
    double alpha = double(inserted) / double(t);

    // b) среднее число шагов на успешную вставку
    double avg_steps = double(steps) / double(inserted);

    cout << '\n';
    cout << '\n';

    for (size_t i = 0; i < static_cast<size_t>(t); ++i)
        cout <<"["<< i << "]: " << mas[i] << '\t';

    cout << '\n';
    cout << "Размер таблицы t = " << t << "\n";
    cout << "Успешно вставлено: " << inserted << " из " << n << "\n";
    cout << "Коэффициент заполнения α = " << alpha << "\n";
    cout << "Среднее число шагов на вставку = " << avg_steps << "\n\n";

    int ch;
    cout << "===МЕНЮ УПРАВЛЕНИЯ ЭЛЕМЕНТАМИ===" << endl;
    cout << "1. Вывести таблицу и статистику" << endl;
    cout << "2. Поиск" << endl;
    cout << "3. Удалить" << endl;
    cout << "4. Добавить" << endl;
    cout << "5. Добавить случайно" << endl;
    cout << "6. Заменить" << endl;
    
    while (true){
        cin >> ch;
        
        int val, val1, val2;
        switch (ch) {
            case 1: {
                // a) коэффициент заполнения
                double alpha = double(inserted) / double(t);
                
                // b) среднее число шагов на успешную вставку
                double avg_steps = double(steps) / double(inserted);
                
                cout << '\n';
                cout << '\n';
                
                for (size_t i = 0; i < static_cast<size_t>(t); ++i)
                    cout <<"[" <<i << "]: " << mas[i] << '\t';
                
                cout << '\n';
                cout << "Размер таблицы t = " << t << "\n";
                cout << "Успешно вставлено: " << inserted << " из " << n << "\n";
                cout << "Коэффициент заполнения α = " << alpha << "\n";
                cout << "Среднее число шагов на вставку = " << avg_steps << "\n\n";
                break;
            }
            case 2: {
                cout << "найти: ";
                cin >> val;
                if (val == 0){
                    cout << "val != 0" << endl;
                    break;
                }
                
                auto pos = locate(mas, t, val, max_retry);
                if (pos.has_value()) {
                    cout << "Найден: " << val << " по адресу " << *pos << "\n";
                } else {
                    cout << "искомое значение не найдено\n";
                }
                break;
            }
            case 3:{
                cout << "удалить: ";
                cin >> val;
                if (val == 0){
                    cout << "val != 0" << endl;
                    break;
                }
                
                
                auto pos = del(mas, t, val, max_retry);
                if (pos.has_value()) {
                    cout << "удалено с pos: " << *pos << "\n";
                } else {
                    cout << "Элемент не найден, удалять нечего\n";
                }
                break;
            }
            case 4:{
                cout << "добавить: ";
                cin >> val;
                if (val == 0){
                    cout << "val != 0" << endl;
                    break;
                }
                
                
                auto pos = locate(mas, t, val, max_retry);
                if (pos.has_value()) {
                    cout << "данное значение уже есть на pos: "<< *pos << "\n";
                } else {
                    auto indx =add(mas, t, val, max_retry);
                    if (indx.has_value())
                        cout << "вставлено на indx: " << *indx << "\n";
                    else
                        cout << "ошибка вставки\n";
                    
                }
                break;
            }
            case 5:{
                cout << "сгенерировать n: ";
                
                cin >> val;
                vector<int> rand;
                for (int i = 0; i < val; ++i) {
                    int key;
                    do {
                        key = std::rand() % (999 - 100 + 1) + 100;
                    } while (find(rand.begin(), rand.end(), key) != rand.end());
                    rand.push_back(key);
                }


                for (int ins = 0; ins < val; ++ins) {
                    int key = randomized[ins];
                    
                    auto pos = add(mas, t, key, max_retry);
                    if (pos.has_value()){
                        cout << "Успешно вставлен n: "<<ins<< " знач. "<<key<< " на pos: " << *pos << endl;
                    }
                    else{
                        printf("Ошибка при генерации\n");
                    }
                }
                break;
            }
            case 6:{
                cout << "заменить: ";
                cin >> val1;
                cout << "на: ";
                cin >> val2;
                if (val1 == 0){
                    cout << "val != 0" << endl;
                    break;
                }
                
                auto pos1 = del(mas, t, val1, max_retry);
                if (pos1.has_value()) {
                    cout << "удалено с pos: " << *pos1 << "\n";
                } else {
                    cout << "заменяемый элемент не найден\n";
                }
                
                auto pos2 = locate(mas, t, val2, max_retry);
                if (pos2.has_value()) {
                    cout << "данное значение уже есть на pos: "<< *pos2 << "\n";
                } else {
                    auto indx =add(mas, t, val2, max_retry);
                    if (indx.has_value())
                        cout << "вставлено на indx: " << *indx << "\n";
                    else
                        cout << "ошибка вставки\n";
                    
                }
                break;
            }
                
            default:
                cout << "введите комманду заново" << endl;
                break;
        }
    }

    return 0;
}
