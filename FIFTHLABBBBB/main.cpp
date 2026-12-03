/** @file main.cpp
 *  @brief Пример заполнения кольцевого буфера и удаления значения.
 */
#include "RingBuffer.h"
#include <iostream>

/** @brief Показывает границы истории после переполнения и удаления. */
int main()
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
