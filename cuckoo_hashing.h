//
// Created by cartercpp on 6/17/26.
//

#ifndef CUCKOOHASHING_CUCKOO_HASHING_H
#define CUCKOOHASHING_CUCKOO_HASHING_H

#include <stdexcept>
#include <array>
#include <optional>
#include <cstddef>

template <std::totally_ordered ValueType, std::size_t Capacity, typename HashOne, typename HashTwo>
    requires requires (HashOne h1, HashTwo h2, ValueType value) {
        {h1(value)} -> std::convertible_to<std::size_t>;
        {h2(value)} -> std::convertible_to<std::size_t>;
    }
class cuckoo_hashing
{
public:

    // CONSTRUCTORS & STUFF

    constexpr cuckoo_hashing(HashOne hash1, HashTwo hash2)
        : m_hash1{hash1}, m_hash2{hash2}, m_size(0)
    {}

    // METHODS & STUFF

    constexpr bool contains(const ValueType& value) const
    {
        const std::size_t i1 = m_hash1(value) % Capacity,
                          i2 = m_hash2(value) % Capacity;

        return (m_table1[i1] && (*m_table1[i1] == value)) || (m_table2[i2] && (*m_table2[i2] == value));
    }

    constexpr void remove(const ValueType& value)
    {
        if (const std::size_t i1 = m_hash1(value) % Capacity; m_table1[i1] && (*m_table1[i1] == value))
        {
            m_table1[i1].reset();
            --m_size;
        }
        else if (const std::size_t i2 = m_hash2(value) % Capacity; m_table2[i2] && (*m_table2[i2] == value))
        {
            m_table2[i2].reset();
            --m_size;
        }
    }

    constexpr void insert(ValueType value)
    {
        bool insertMade = false,
             useTable1 = true;

        for (int i = 0; (i < s_maxEvictions) && !insertMade; ++i)
        {
            auto& tableRef{useTable1 ? m_table1 : m_table2};
            const std::size_t insertIndex = (useTable1 ? m_hash1(value) : m_hash2(value)) % Capacity;

            useTable1 = !useTable1;

            if (tableRef[insertIndex])
            {
                if (*tableRef[insertIndex] == value)
                    return;
                else
                    std::swap(*tableRef[insertIndex], value);
            }
            else
            {
                tableRef[insertIndex] = value;
                insertMade = true;
                ++m_size;
            }
        }

        if (!insertMade)
            throw std::runtime_error{"Insertion failed--insufficient capacity"};
    }

    constexpr std::size_t size() const noexcept
    {
        return m_size;
    }

    constexpr bool empty() const noexcept
    {
        return m_size == 0;
    }

private:

    static constexpr int s_maxEvictions = 32;

    std::array<std::optional<ValueType>, Capacity> m_table1,
                                                   m_table2;
    HashOne m_hash1;
    HashTwo m_hash2;
    std::size_t m_size;
};

#endif //CUCKOOHASHING_CUCKOO_HASHING_H