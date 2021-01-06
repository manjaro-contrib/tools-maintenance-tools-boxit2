#pragma once
#include <sys/stat.h>
#include <any>
class node_data {
    virtual struct stat getattr() = 0;
    virtual std::any read() = 0;
};

class node_data_branch : public node_data {
    virtual struct stat getattr()
    {

    }
};

class node_data_repo : public node_data {
};

class node_data_package : public node_data {
};
