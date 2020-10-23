#pragma once
#include <map>
#include <utility>

template <typename TKey1, typename TKey2, typename TValue>
class double_map : public std::map<std::pair<TKey1, TKey2>, TValue>
{
public:
    double_map() = default;


private:
    class double_map_index_proxy{
        TKey1 i;

        TValue& operator[](const TKey2& j) const{
            return at(std::make_pair(i,j));
        }
    };

public:
    double_map_index_proxy operator[](const TKey1& i){
        return double_map_index_proxy{i};
    }

};
