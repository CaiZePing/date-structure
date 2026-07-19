#include "sdu.hpp"

int main() {
    sdu s(10);

    s.unite(1,6);
    s.show();
    
    s.unite(1,7);
    s.unite(1,8);
    s.unite(1,9);
    
    s.unite(2,3);
    s.unite(2,4);
    s.unite(2,5);

    s.show();

    return 0;
}