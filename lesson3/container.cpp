#include <array>
#include <deque>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <list>
#include <random>
#include <sstream>
#include <string>
#include <vector>

#include "first.h"
#include "second.h"

int main()
{
    constexpr std::size_t M = 14;
    constexpr int N = 2;
    using T1 = double;
    using T2 = int;
    
    //рандом от -n до n
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<T1> dist(-N, N);

    // создание контейнеров
    std::array<T1, M> a{};
    std::vector<T1> v(M);
    std::list<T1> l(M);
    std::deque<T1> d(M);

    //заполнение массива рандом числами
    for (T1& x : a) x = dist(gen);
    for (T1& x : v) x = dist(gen);
    for (T1& x : l) x = dist(gen);
    for (T1& x : d) x = dist(gen);

    // Один общий второй аргумент для обеих функций.
    const T1 b = dist(gen);

    // контейнеры результатов
    // plain без случайной добавки, modified с добавкой.
    // array -> vector
    std::vector<T2> a_plain(M), a_modified(M);
    // vector -> list
    std::list<T2> v_plain, v_modified;
    // list -> deque
    std::deque<T2> l_plain, l_modified;
    // deque -> array
    std::array<T2, M> d_plain{}, d_modified{};

    // Классический for
    for (std::size_t i = 0; i < M; ++i)
    {
        a_plain[i] = first::average<T1, T2>(a[i], b);
        a_modified[i] = second::average<T1, T2>(a[i], b);
    }

    for (std::size_t i = 0; i < M; ++i)
    {
        v_plain.push_back(first::average<T1, T2>(v[i], b));
        v_modified.push_back(second::average<T1, T2>(v[i], b));
    }

    // for с итераторами
    for (auto it = l.begin(); it != l.end(); ++it)
    {
        l_plain.push_back(first::average<T1, T2>(*it, b));
        l_modified.push_back(second::average<T1, T2>(*it, b));
    }

    // Range-based for.
    std::size_t index = 0;
    for (const T1& x : d)
    {
        d_plain[index] = first::average<T1, T2>(x, b);
        d_modified[index] = second::average<T1, T2>(x, b);
        ++index;
    }

    // Формируем все строки таблицы одним циклом.
    std::vector<std::string> rows;
    auto l_it = l.begin();
    auto v_plain_it = v_plain.begin();
    auto v_modified_it = v_modified.begin();

    for (std::size_t i = 0; i < M; ++i)
    {
        std::ostringstream row;
        row << std::fixed << std::setprecision(4)
            << "| " << a[i] << " | " << a_plain[i]
            << " | " << a_modified[i]
            << " | " << v[i] << " | " << *v_plain_it
            << " | " << *v_modified_it
            << " | " << *l_it << " | " << l_plain[i]
            << " | " << l_modified[i]
            << " | " << d[i] << " | " << d_plain[i]
            << " | " << d_modified[i] << " |\n";

        rows.push_back(row.str());
        ++l_it;
        ++v_plain_it;
        ++v_modified_it;
    }

    // Собираем Markdown и записываем в файл
    std::ostringstream markdown;
    markdown << "# Results\n\n"
             << "M = " << M << ", N = " << N
             << ", T1 = double, T2 = int\n\n"
             << std::setprecision(17) << "b = " << b << "\n\n"
             << "plain = first::average; modified = second::average.\n\n"
             << "Result containers: array -> vector, vector -> list, "
             << "list -> deque, deque -> array.\n\n"
             << "| array | plain | modified "
             << "| vector | plain | modified "
             << "| list | plain | modified "
             << "| deque | plain | modified |\n"
             << "| --- | --- | --- | --- | --- | --- "
             << "| --- | --- | --- | --- | --- | --- |\n";

    for (const std::string& row : rows)
    {
        markdown << row;
    }

    std::ofstream file("result.md");
    if (!file)
    {
        std::cerr << "Cannot open result.md\n";
        return 1;
    }

    file << markdown.str();
    file.close();
    if (!file)
    {
        std::cerr << "Cannot write result.md\n";
        return 1;
    }

    std::cout << markdown.str();
    return 0;
}
