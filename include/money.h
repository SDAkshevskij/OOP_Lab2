#pragma once 

#include <stdlib.h>
#include <string>
#include <initializer_list>

class Money {
    public:
        Money();
        Money(const int size, unsigned char t = '0');
        Money(const std::initializer_list<unsigned char> &t);
        Money(const std::string &t);
        Money(const Money& other);
        Money(Money&& other) noexcept;
        virtual ~Money() noexcept;

        unsigned char *get_data() const;
        int get_len() const;
        int get_capacity() const;
        std::string to_string() const;

        friend std::ostream& operator<<(std::ostream& os, const Money& money);
        Money add(const Money &other) const;
        Money subtract(const Money &other) const;
        Money clone() const;

        bool less_then(const Money &other) const;
        bool greater_then(const Money &other) const;
        bool equal(const Money &other) const;

    private:

        unsigned char *data = nullptr;
        int len = 0;
        int capacity = 0;
        
        std::string remove_leading_zeros(const std::string &str) const;
};