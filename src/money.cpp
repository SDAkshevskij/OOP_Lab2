#include <stdlib.h>
#include <string>
#include <iostream>
#include <initializer_list>
#include <algorithm>
#include "../include/money.h"

Money::Money(){}

Money::Money(const int size, unsigned char t) 
    : len(size), capacity(size), data(new unsigned char[size]){
    if(!isdigit(t)) throw new std::invalid_argument("filler must be a digit");
    
    for (int i = 0; i < size; i++){
        data[i] = t;
    }
}

Money::Money(const std::initializer_list<unsigned char> &t) 
    : len(t.size()), capacity(t.size()), data(new unsigned char[t.size()]){
    
    int i = len - 1;
    for (unsigned char val: t) {
        if(!isdigit(val)) throw new std::invalid_argument("element must be a digit");

        data[i] = val;
        i--;
    }

    //removeLeadingZeros();
}

Money::Money(const std::string &t) 
: len(t.size()), capacity(t.size()), data(new unsigned char[t.size()]){

    int i = len - 1;
    for (char c: t){
        if(!isdigit(c)) throw new std::invalid_argument("element must be a digit");

        data[i] = c;
        i--;
    }

    //removeLeadingZeros();
}

Money::Money(const Money& other) 
: len(other.len), capacity(other.capacity), data(new unsigned char[capacity]){

    for (int i = 0; i < other.len; i++) {
        data[i] = other.data[i];
    }

    //removeLeadingZeros();
}

Money::Money(Money&& other) noexcept
    : len(other.len), capacity(other.capacity), data(other.data) {
        other.data = nullptr;
        other.len = 0;
        other.capacity = 0;
    }

Money::~Money() noexcept {
    delete[] data;
}


unsigned char *Money::getData() const {
    return data;
}
int Money::getLen() const {
    return len;
}
int Money::getCapacity() const {
    return capacity;
}

std::string Money::toString() const {
    std::string res = "";
    if (len == 2) res += '0';
    else if (len == 1) res += "0.0";
    else if (len == 0) res += "0.00";
    for (int i = len - 1; i >= 0; i--) {
        if (i == 1) {
            res += '.';
        }
        res += data[i];
    }
    res = removeLeadingZeros(res);
    return res;
}

std::string Money::removeLeadingZeros(const std::string &str) const {
    int leadingZerosAmount = 0;
    for (int i = 0; i < str.length() && str[i] == '0'; i++) {
        leadingZerosAmount++;
    }

    if (leadingZerosAmount == 0) return str;

    std::string newString = "";
    if (str[leadingZerosAmount] == '.') newString += '0';

    for (int i = leadingZerosAmount; i < str.length(); i++) {
        newString += str[i];
    }

    return newString;
}

std::ostream& operator<<(std::ostream& os, const Money& money){
    os << money.toString();
    return os;
}

Money Money::add(const Money &other) const {
    int maxLen = std::max(len, other.len);
    int minLen = std::min(len, other.len);
    Money res = Money(maxLen + 1);
    int curRank = 0;

    for (int i = 0; i < minLen; i++) {
        int val1 = data[i] - '0';
        int val2 = other.data[i] - '0';
        int sum = val1 + val2 + curRank;

        curRank = sum / 10;
        res.data[i] = '0' + (sum % 10);
    }

    unsigned char *highestNum;
    if (len > other.len) {
        highestNum = data;
    }
    else {
        highestNum = other.data;
    }

    for (int i = minLen; i < maxLen; i++) {
        int sum = (highestNum[i] - '0') + curRank;
        curRank = sum / 10;
        res.data[i] = '0' + (sum % 10);
    }
    if (curRank != 0) {
        res.data[maxLen] = '0' + curRank;
    }

    return res;
}

Money Money::subtract(const Money &other) const {
    int maxLen = std::max(len, other.len);
    int minLen = std::min(len, other.len);
    Money res = Money(maxLen);

    int debt = 0;
    unsigned char *larger = data;
    unsigned char *smaller = other.data;

    if (this->less_then(other)) {
        larger = other.data;
        smaller = data;
    }

    for (int i = 0; i < minLen; i++) {
        int val1 = larger[i] - '0';
        int val2 = smaller[i] - '0';
        int sub = val1 - val2 - debt;

        if (sub < 0) {
            debt = 1;
            sub += 10;
        }
        else {
            debt = 0;
        }

        res.data[i] = sub + '0';
    }
    
    for (int i = minLen; i < maxLen; i++) {
        int sub = larger[i] - '0' - debt;

        if (sub < 0) {
            debt = 1;
            sub += 10;
        }
        else if (sub == 0 && i == maxLen - 1) {
            if( i == 2) {
                res.data[i] = '0';
            }
            break;
        }
        else {
            debt = 0;
        }

        res.data[i] = sub + '0';
    }
    return res;
}

Money Money::clone() {
    return Money(*this);
}

bool Money::less_then(const Money& other) const {
    int maxLen;
    int minLen;
    unsigned char *lessLenNum;
    unsigned char *greaterLenNum;

    if (len < other.len) {
        minLen = len;
        maxLen = other.len;
        lessLenNum = data;
        greaterLenNum = other.data;
    }
    else {
        minLen = other.len;
        maxLen = len;
        lessLenNum = other.data;
        greaterLenNum = data;
    }

    for (int i = maxLen - 1; i >= minLen; i--) {
        if (greaterLenNum[i] != '0') {
            return greaterLenNum != data;
        }
    }
    for (int i = minLen - 1; i >= 0; i--) {
        if (data[i] > other.data[i]) {
            return false;
        }
        else if (data[i] < other.data[i]) {
            return true;
        }
    }

    return false;
}

bool Money::greater_then(const Money& other) const {
    return !(this->less_then(other));
}

bool Money::equal(const Money& other) const {
    if (&other == this) return true;

    if (len != other.len) return false;

    for (int i = 0; i < len; i++) {
        if (data[i] != other.data[i]) {
            return false;
        }
    }
    return true;
}