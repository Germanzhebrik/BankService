#pragma once
#include <memory>
#include <vector>
#include <string>

template <typename T>
class IBaseInterface {
public:

    virtual void save(const T& obj) = 0;

    virtual std::unique_ptr<T> findById(const std::string& id) const = 0;

    virtual std::vector<std::unique_ptr<T>> findAll() const = 0;

    virtual bool remove(const std::string& id) = 0;
    virtual ~IBaseInterface() = default;
};