/** @file RingBuffer.h
 *  @brief Кольцевой буфер фиксированной ёмкости.
 */
#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <cstddef>
#include <stdexcept>
#include <type_traits>

/**
 * @brief Хранит последние Capacity значений в порядке добавления.
 * @tparam T Тип значения с конструктором по умолчанию и копирующим присваиванием.
 * @tparam Capacity Максимальное количество значений, больше нуля.
 */
template <typename T, std::size_t Capacity>
class RingBuffer
{
    static_assert(Capacity > 0, "Capacity must be positive");
    static_assert(std::is_default_constructible<T>::value &&
                  std::is_copy_assignable<T>::value,
                  "T must be default constructible and copy assignable");

    T data[Capacity]{};      ///< Ячейки для хранения значений.
    std::size_t first = 0;   ///< Индекс самого старого значения.
    std::size_t count = 0;   ///< Количество занятых ячеек.

public:
    /** @brief Добавляет значение. В полном буфере заменяет самое старое.
     *  @param value Новое значение.
     */
    void push(const T& value)
    {
        data[(first + count) % Capacity] = value;
        if (count == Capacity)
            first = (first + 1) % Capacity;
        else
            ++count;
    }

    /** @brief Удаляет самое старое значение.
     *  @throws std::out_of_range Если буфер пуст.
     */
    void pop()
    {
        if (count == 0)
            throw std::out_of_range("RingBuffer is empty");
        first = (first + 1) % Capacity;
        --count;
    }

    /** @brief Возвращает ссылку на самое старое значение.
     *  @throws std::out_of_range Если буфер пуст.
     */
    const T& front() const
    {
        if (count == 0)
            throw std::out_of_range("RingBuffer is empty");
        return data[first];
    }

    /** @brief Возвращает ссылку на последнее добавленное значение.
     *  @throws std::out_of_range Если буфер пуст.
     */
    const T& back() const
    {
        if (count == 0)
            throw std::out_of_range("RingBuffer is empty");
        return data[(first + count - 1) % Capacity];
    }
};

#endif
