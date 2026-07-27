#ifndef ITEM_H
#define ITEM_H
#pragma once
#include <string>

struct Item {
    std::string name;
    int price;
    int ItemCode;

    void PrintInfo() const;
};

#endif