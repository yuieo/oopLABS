/** @file main.cpp
 *  @brief Загрузка десяти буферов из файла и проверка их работы.
 */
#include "RingBuffer.h"
#include <array>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>

using TemperatureBuffer = RingBuffer<int, 3>;
using BufferList = std::array<TemperatureBuffer, 10>;

/** @brief Читает десять строк, по три целых температуры на буфер. */
BufferList loadBuffers()
{
    std::ifstream file("buffers.txt");
    if (!file)
        throw std::runtime_error("Не удалось открыть buffers.txt");

    BufferList buffers;
    std::string line;
    for (std::size_t i = 0; i < buffers.size(); ++i)
    {
        if (!std::getline(file, line))
            throw std::runtime_error("Отсутствует строка " + std::to_string(i + 1));
        std::istringstream row(line);
        std::string extra;
        int first, second, third;
        if (!(row >> first >> second >> third) || row >> extra)
            throw std::runtime_error("Ожидались три целых числа в строке " +
                                     std::to_string(i + 1));
        buffers[i].push(first);
        buffers[i].push(second);
        buffers[i].push(third);
    }
    file >> std::ws;
    if (!file.eof() || file.bad())
        throw std::runtime_error("В buffers.txt должно быть ровно десять записей");
    return buffers;
}

/** @brief Сообщает, какое ожидаемое свойство не выполнилось. */
void check(bool condition, const char* message)
{
    if (!condition)
        throw std::runtime_error(message);
}

/** @brief Проверяет переполнение, копирование и удаление на каждом буфере из файла. */
void testBuffers(const BufferList& buffers)
{
    for (const TemperatureBuffer& original : buffers)
    {
        TemperatureBuffer buffer(original);
        const int oldest = original.front();
        const int newest = original.back();
        buffer.pop();
        const int middle = buffer.front();
        check(movingAverage(original) == (static_cast<long double>(oldest) + middle + newest) / 3,
              "Ошибка среднего значения");

        buffer = original;
        buffer.push(42);
        TemperatureBuffer copy(buffer);
        for (int expected : {middle, newest, 42})
        {
            check(copy.front() == expected, "Ошибка порядка после переполнения");
            copy.pop();
        }
        try
        {
            copy.pop();
            throw std::runtime_error("Удаление из пустого буфера прошло без ошибки");
        }
        catch (const std::out_of_range&)
        {
            // Ожидаемое поведение пустого буфера.
        }
        check(original.front() == oldest && original.back() == newest,
              "Изменился исходный буфер");
    }
}

/** @brief Показывает работу методов буфера и шаблонных функций. */
void showExample()
{
    RingBuffer<int, 3> buffer;
    buffer.push(10);
    buffer.push(20);
    buffer.push(30);
    buffer.push(40);

    std::cout << "После push(40): " << buffer.front() << ' '
              << buffer.back() << '\n';
    std::cout << "Среднее: " << movingAverage(buffer) << '\n';
    RingBuffer<int, 3> history(buffer);
    buffer.pop();
    std::cout << "После pop(): " << buffer.front() << ' '
              << buffer.back() << '\n';
    std::cout << "Копия:";
    for (int i = 0; i < 3; ++i)
    {
        std::cout << ' ';
        printReading(std::cout, history.front());
        history.pop();
    }
    std::cout << '\n';
    std::cout << "Максимум до создания датчика: "
              << RingBuffer<int, 3>::getMaxCapacity() << '\n';
    RingBuffer<bool, 8> sensor;
    sensor.push(true);
    std::cout << "Датчик: ";
    printReading(std::cout, sensor.back());
    std::cout << '\n';
    std::cout << "Максимум после создания датчика: "
              << RingBuffer<int, 3>::getMaxCapacity() << '\n';
}

/** @brief Загружает исходные данные, запускает проверки и выводит пример. */
int main()
{
    try
    {
        const BufferList buffers = loadBuffers();
        testBuffers(buffers);
        std::cout << "Проверены буферы из файла: " << buffers.size() << '\n';
        showExample();
    }
    catch (const std::exception& error)
    {
        std::cerr << "Ошибка: " << error.what() << '\n';
        return 1;
    }
}
