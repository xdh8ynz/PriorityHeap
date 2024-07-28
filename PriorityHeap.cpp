/**************************************************************
    РЕАЛИЗАЦИЯ СТРУКТУРЫ ДАННЫХ: КУЧА С ПРИОРИТЕТОМ
    (вершина - максимальный элемент)
    Доступные операции:
    1) добавление элемента
    2) возврат максимума
***************************************************************/

#include <iostream>
#include <cassert>
#include <vector>
#include <cinttypes>

using namespace std;

vector <int64_t> priority_heap(1e7);
int32_t heap_size=0;

// Рассеивание вниз (для сортировки)
void siftDown(size_t pos)
{
    size_t left, right,j;
    while (pos*2 + 1 < heap_size) // пока есть левый сын
    {
        left = pos*2 + 1; // левый сын
        right = pos*2 + 2; // правый сын
        // выбор максимума из двух сыновей
        if ((right<heap_size) &&
        (priority_heap[right] > priority_heap[left]))
        {
            j = right;
        }
        else
        {
            j = left;
        }
        // предок максимален --> не меняем
        if (priority_heap[pos] >= priority_heap[j])
            break;
        // меняем местами предка и сына
        swap(priority_heap[pos], priority_heap[j]);
        // продолжаем сортировку с позиции сына
        pos = j;
    }
}


// Возврат максимума: возвращаем вершину,
// вершина --> последний элемент, сортируем
int64_t getMax()
{
    // проверка на пустоту кучи
    assert(heap_size > 0);
    // максимум <=> вершина кучи
    int64_t maxx = priority_heap[0];
    // вершина кучи -> последний элемент
    priority_heap[0] = priority_heap[heap_size - 1];
    // "удаляем" последний элемент
    heap_size -= 1;
    // сортируем дерево с вершины к
    // листьям (сверху вниз)
    siftDown(0);
    return maxx;
}


// Рассеивание вверх (для сортировки)
void siftUp(size_t pos)
{
    // не достигли корня дерева
    // и родитель меньше сына ==> сортируем
    while ((pos>0) &&
    (priority_heap[pos] > priority_heap[(pos-1)/2]))
    {
        // меняем местами родителя и сына
        swap(priority_heap[pos], priority_heap[(pos-1)/2]);
        // продолжает сортировку с родителя
        pos = (pos-1)/2;
    }
}


// Вставка элемента (в конец)
void insertElement(int64_t x)
{
    // увеличиваем размер кучи
    heap_size++;
    // добавляем элемент
    priority_heap[heap_size-1] = x;
    // сортируем кучу (снизу вверх)
    siftUp(heap_size-1);
}


void solve()
{
    int n;
    int64_t x;
    size_t pos,pos_r,pos_l;
    string line;

    cout << "Введите количество операций:\n";
    cin >> n;
    cout << "Введите Insert x, если хотите добавить элемент\n"
    << "Для получения максимума кучи - любой другой элемент";
    while (n--)
    {
        cin >> line;

        if (line == "Insert")
        {
            cin >> x;
            insertElement(x);
        }
        else
        {
           cout << getMax() << "\n";
        }
    }
}


int main()
{
    ios_base::sync_with_stdio(0);
    cin.tie(0);

    solve();

    cout.tie(0);
    return 0;
}
