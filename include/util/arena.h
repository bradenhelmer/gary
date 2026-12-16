#pragma once

#include <cstddef>
#include <memory>
#include <new>
class Arena {

private:
    std::unique_ptr<std::byte[]> storage;
    std::size_t _capacity;
    std::size_t offset = 0;

    void *allocate_bytes(std::size_t size, std::size_t alignment) {
        auto *begin = storage.get();
        auto *current = begin + offset;

        void *ptr = current;
        std::size_t space = _capacity - offset;

        void *aligned = std::align(alignment, size, ptr, space);
        if (aligned == nullptr) {
            throw std::bad_alloc{};
        }

        auto aligned_offset = static_cast<std::byte *>(aligned) - begin;

        offset = aligned_offset + size;
        return aligned;
    }

public:
    explicit Arena(std::size_t capacity)
        : storage(std::make_unique<std::byte[]>(capacity)), _capacity(capacity) {}
    Arena(const Arena &) = delete;
    Arena &operator=(const Arena &) = delete;

    Arena(const Arena &&) noexcept = delete;
    Arena &operator=(const Arena &&) noexcept = delete;

    ~Arena() { reset(); }

    template <typename T, typename... Args>
        requires std::constructible_from<T, Args...>
    T *allocate(Args &&...args) {
        void *mem = allocate_bytes(sizeof(T), alignof(T));
        return std::construct_at(static_cast<T *>(mem), std::forward<Args>(args)...);
    }

    template <typename T> T *allocate_many(std::size_t count) {
        void *mem = allocate_bytes(sizeof(T) * count, alignof(T));
        return static_cast<T *>(mem);
    }

    void reset() noexcept { offset = 0; }
    std::size_t capacity() const { return _capacity; }
};
