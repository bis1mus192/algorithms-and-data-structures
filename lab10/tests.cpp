#include "trees.hpp"
#include "trie.hpp"
#include <climits>
#include <numeric>
#include <random>
#include <set>
#include <sstream>

namespace {
void require(bool ok, const char* message) {
    if (!ok) throw std::runtime_error(message);
}
template<class F> void invalid(F f) {
    bool caught = false;
    try { f(); } catch (const std::invalid_argument&) { caught = true; }
    require(caught,"Invalid Trie input was accepted");
}
}
// Проверяем инварианты после изменений, затем сравниваем со стандартным множеством.
void runTests() {
    using namespace lab10;
    for (const auto& keys : std::vector<std::vector<int>>{
             {30,20,10},{10,20,30},{30,10,20},{10,30,20}}) {
        AVLTree<int> t;
        for (int k : keys) { require(t.insert(k),"Rotation insert"); require(t.valid(),"Rotation invariant"); }
        require(t.height()==2 && t.lca(10,30)==20,"LL/RR/LR/RL root");
    }
    AVLTree<int> edge;
    require(!edge.remove(0) && !edge.lca(0,0) && edge.height()==0,"Empty AVL");
    for (int k : {0,INT_MIN,INT_MAX}) edge.insert(k);
    require(!edge.insert(0) && edge.size()==3,"AVL duplicate");
    require(edge.lca(INT_MIN,INT_MAX)==0 && edge.lca(0,0)==0,"LCA extremes");
    require(edge.lca(INT_MAX,INT_MIN)==0 && !edge.lca(0,17),"LCA order/missing");
    require(edge.remove(0) && edge.remove(INT_MIN) && edge.remove(INT_MAX),"Delete root/last");
    require(edge.valid() && edge.size()==0,"Empty after deletion");
    // Все 5040 порядков вставки: после каждого удаления проверяем высоты и BST.
    // Перебор перестановок покрывает все порядки вставки семи разных ключей.
    std::vector<int> perm(7); std::iota(perm.begin(),perm.end(),0);
    do {
        AVLTree<int> t;
        std::set<int> expected;
        for (int k : perm) {
            t.insert(k); expected.insert(k);
            require(t.valid(),"Exhaustive insertion");
        }
        for (int k : perm) {
            require(t.remove(k),"Exhaustive removal"); expected.erase(k);
            require(t.valid() && t.inOrder()==std::vector<int>(expected.begin(),expected.end()),"Deletion invariant");
        }
    } while (std::next_permutation(perm.begin(),perm.end()));
    // Фиксированное начальное состояние делает случайные проверки повторяемыми.
    std::mt19937 rng(1008);
    AVLTree<int> avl;
    std::set<int> expected;
    for (int i=0; i<10000; ++i) {
        int key=static_cast<int>(rng()%1000)-500;
        switch (rng()%3) {
        case 0: require(avl.insert(key)==expected.insert(key).second,"Random insert"); break;
        case 1: require(avl.remove(key)==(expected.erase(key)!=0),"Random remove"); break;
        default: require(avl.search(key)==(expected.count(key)!=0),"Random search");
        }
        require(avl.valid() && avl.inOrder()==std::vector<int>(expected.begin(),expected.end()),"Random AVL invariant");
    }
    BST<int> bst;
    for (int i=0; i<10000; ++i) bst.insert(i);
    require(bst.height()==10000 && bst.size()==10000 && bst.search(9999) && !bst.search(10000),"Skew BST");
    require(!bst.insert(9999) && bst.inOrder().size()==10000,"BST duplicate/traversal");
    Trie trie;
    require(!trie.search("") && trie.startsWith("") && !trie.remove(""),"Empty Trie");
    require(trie.insert("") && trie.search("") && trie.remove(""),"Empty word");
    for (const auto& w : {"car","cart","cat","catfish","dog"}) trie.insert(w);
    require(!trie.insert("cat") && !trie.search("ca") && trie.startsWith("ca"),"Word vs prefix");
    require(trie.wordsByPrefix("ca")==std::vector<std::string>({"car","cart","cat","catfish"}),"Prefix list");
    require(trie.remove("car") && trie.search("cart") && !trie.search("car"),"Keep longer word");
    require(trie.remove("catfish") && trie.search("cat") && !trie.startsWith("catf"),"Prune suffix");
    require(!trie.remove("missing"),"Missing Trie removal");
    invalid([&]{trie.insert("abc!");}); invalid([&]{trie.search("Cat");});
    invalid([&]{trie.remove("123");}); invalid([&]{trie.startsWith(" ");});
    invalid([&]{trie.insert(std::string(257,'a'));});
    require(!trie.startsWith("ab"),"Invalid insertion mutated Trie");
    require(trie.insert(std::string(256,'a')) && trie.remove(std::string(256,'a')),"Max word length");
    Trie imported;
    // Проверяем импорт с BOM, повторами и недопустимыми словами.
    std::istringstream in("\xEF\xBB\xBF" "cat car\r\ncat BAD cat! dog 123");
    auto stats=imported.importStream(in);
    require(stats.added==3 && stats.duplicates==1 && stats.rejected==3,"Import counters/BOM");
    std::istringstream empty;
    require(imported.importStream(empty).added==0,"Empty import");
    bool readError=false;
    std::istringstream broken; broken.setstate(std::ios::badbit);
    try { imported.importStream(broken); } catch (const std::runtime_error&) { readError=true; }
    require(readError,"Read error ignored");
    Trie randomTrie;
    std::set<std::string> words;
    for (int i=0; i<5000; ++i) {
        std::string w;
        for (unsigned j=0, n=rng()%7; j<n; ++j) w+=static_cast<char>('a'+rng()%4);
        if (rng()%2) require(randomTrie.insert(w)==words.insert(w).second,"Random Trie insert");
        else require(randomTrie.remove(w)==(words.erase(w)!=0),"Random Trie erase");
        require(randomTrie.search(w)==(words.count(w)!=0),"Random Trie search");
        require(randomTrie.wordsByPrefix("")==std::vector<std::string>(words.begin(),words.end()),"Random Trie contents");
    }
    AVLTree<std::string> strings;
    for (const auto& w : words) strings.insert(w);
    require(strings.valid() && strings.inOrder()==std::vector<std::string>(words.begin(),words.end()),"String AVL");
    require(strings.remove("") && strings.valid(),"String AVL delete");
}
