#pragma once

#include <string>
#include <unordered_map>
#include <cstdint>

struct Node
{
    Node* prev = nullptr;
    Node* next = nullptr;
    Node* rand = nullptr;
    std::string data;
};

class List
{
public:
    List() = default;
    List(const List&) = delete;
    List& operator=(const List&) = delete;
    ~List();

    void clear();
    size_t size() const { return size_; }
    bool creat_list(const std::string& filename);
    void serialize_binary(const std::string& filename) const;
    void deserialize_binary(const std::string& filename);
    void print() const;

private:
    static constexpr uint64_t MAX_NODES = 1'000'000;
    static constexpr uint64_t MAX_DATA_LEN = 1000;

    void _push_back_with_rand_index(std::string&& str, int64_t randIndex);
    void _resolve_rand_links();

    Node* head_ = nullptr;
    Node* tail_ = nullptr;

    std::unordered_map<uint64_t, Node*> table_indx2node;
    std::unordered_map<Node*, int64_t> table_node2indx;

    uint64_t indx_ = 0;
    uint64_t size_ = 0;
};