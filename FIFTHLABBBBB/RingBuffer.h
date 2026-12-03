/** @file RingBuffer.h
 *  @brief Кольцевой буфер фиксированной ёмкости.
 */
#ifndef RING_BUFFER_H
#define RING_BUFFER_H

#include <algorithm>
#include <cstddef>
#include <cstring>
#include <stdexcept>
#include <type_traits>

/** @brief Копирует непрерывный участок массива поэлементно.
 *  @tparam T Тип элемента.
 *  @tparam ByteCopy Можно ли копировать элементы через memcpy.
 */
template <typename T, bool ByteCopy = std::is_trivially_copyable<T>::value &&
                                      !std::is_volatile<T>::value>
struct RingBlockCopy
{
    /** @brief Присваивает элементы из source ячейкам destination. */
    static void copy(T* destination, const T* source, std::size_t length)
    {
        for (std::size_t i = 0; i < length; ++i)
            destination[i] = source[i];
    }
};

/** @brief Частичная специализация для типов, допускающих побайтовое копирование. */
template <typename T>
struct RingBlockCopy<T, true>
{
    /** @brief Копирует непересекающиеся участки одним вызовом memcpy. */
    static void copy(T* destination, const T* source, std::size_t length)
    {
        std::memcpy(destination, source, length * sizeof(T));
    }
};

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
    /** @brief Создаёт пустой буфер. */
    RingBuffer() = default;

    /** @brief Создаёт копию, размещая самое старое значение в ячейке 0.
     *  @param other Буфер, историю которого нужно скопировать.
     */
    RingBuffer(const RingBuffer& other) : count(other.count)
    {
        const std::size_t tail = std::min(count, Capacity - other.first);
        RingBlockCopy<T>::copy(data, other.data + other.first, tail);
        if (tail < count)
            RingBlockCopy<T>::copy(data + tail, other.data, count - tail);
    }

    /** @brief Присваивает массив и индексы другого буфера. */
    RingBuffer& operator=(const RingBuffer&) = default;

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
