#include "list.h"
#include <fstream>
#include <iostream>
#include <stdexcept>

List::~List()
{
    clear();
}

void List::clear()
{
    Node* cur = head_;
    while (cur)
    {
        Node* next = cur->next;
        delete cur;
        cur = next;
    }

    head_ = tail_ = nullptr;

    table_indx2node.clear();
    table_node2indx.clear();
    indx_ = 0;
    size_ = 0;
}

bool List::creat_list(const std::string& filename)
{
    std::ifstream in(filename);
    if (!in)
        return false;

    clear();

    std::string str;

    while (std::getline(in, str))
    {
        if (str.empty())
            continue;

        auto pos = str.rfind(';');
        if (pos == std::string::npos)
            return false;

        std::string data = str.substr(0, pos);

        int64_t randIndex = -1;

        try
        {
            randIndex = std::stoll(str.substr(pos + 1));
        }
        catch (...)
        {
            return false;
        }

        _push_back_with_rand_index(std::move(data), randIndex);
    }

    _resolve_rand_links();

    return true;
}

void List::serialize_binary(const std::string& filename) const
{
    std::ofstream out(filename, std::ios::binary);
    if (!out)
        throw std::runtime_error("Error: cannot open output file");

    uint64_t count = size_;

    out.write(reinterpret_cast<char*>(&count), sizeof(count));

    std::unordered_map<Node*, uint64_t> table;
    table.reserve(size_);

    uint64_t index = 0;

    for (Node* cur = head_; cur; cur = cur->next)
        table[cur] = index++;

    for (Node* cur = head_; cur; cur = cur->next)
    {
        uint64_t len = cur->data.size();

        out.write(reinterpret_cast<char*>(&len), sizeof(len));
        out.write(cur->data.data(), len);

        int64_t randIndex = -1;

        if (cur->rand)
            randIndex = table[cur->rand];

        out.write(reinterpret_cast<char*>(&randIndex), sizeof(randIndex));
    }
}

void List::deserialize_binary(const std::string& filename)
{
    std::ifstream in(filename, std::ios::binary);

    if (!in)
        throw std::runtime_error("Error: cannot open input file");

    clear();

    uint64_t count = 0;

    in.read(reinterpret_cast<char*>(&count), sizeof(count));

    if (!in)
        throw std::runtime_error("Error: cannot read count");

    if (count > MAX_NODES)
        throw std::runtime_error("Error: too many nodes");

    table_indx2node.reserve(count);
    table_node2indx.reserve(count);

    for (uint64_t i = 0; i < count; ++i)
    {
        uint64_t len = 0;

        in.read(reinterpret_cast<char*>(&len), sizeof(len));

        if (!in)
            throw std::runtime_error("Error: cannot read length");

        if (len > MAX_DATA_LEN)
            throw std::runtime_error("Error: string too long");

        std::string str;
        str.resize(len);

        if (len > 0)
        {
            if (!in.read(str.data(), len))
                throw std::runtime_error("Error: cannot read string");
        }

        int64_t randIndex = -1;
        in.read(reinterpret_cast<char*>(&randIndex), sizeof(randIndex));
        if (!in)
            throw std::runtime_error("Error: cannot read randIndex");

        _push_back_with_rand_index(std::move(str), randIndex);
    }

    _resolve_rand_links();
}

void List::print() const
{
    std::unordered_map<const Node*, uint64_t> index;

    uint64_t i = 0;

    for (Node* cur = head_; cur; cur = cur->next)
        index[cur] = i++;

    i = 0;

    for (Node* cur = head_; cur; cur = cur->next, ++i)
    {
        std::cout << i << " - "
                  << cur->data << "  rand_ptr= ";

        if (cur->rand)
            std::cout << index[cur->rand];
        else
            std::cout << "nullptr";

        std::cout << "\n";
    }
}

void List::_push_back_with_rand_index(std::string&& str, int64_t randIndex)
{
    Node* node = new Node;
    node->data = std::move(str);

    if (!head_)
    {
        head_ = tail_ = node;
    }
    else
    {
        tail_->next = node;
        node->prev = tail_;
        tail_ = node;
    }

    table_indx2node[indx_] = node;

    if (randIndex != -1)
        table_node2indx[node] = randIndex;

    ++indx_;
    ++size_;
}

void List::_resolve_rand_links()
{
    for (auto& [node, randIndex] : table_node2indx)
    {
        if (randIndex < 0 || randIndex >= static_cast<int64_t>(indx_))
            throw std::runtime_error("Error: invalid rand index");

        node->rand = table_indx2node[randIndex];
    }

    table_indx2node.clear();
    table_node2indx.clear();
    indx_ = 0;
}