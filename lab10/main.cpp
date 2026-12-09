#include "trees.hpp"
#include "trie.hpp"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <type_traits>

void runTests();
namespace {
using Clock=std::chrono::steady_clock;
volatile std::size_t checksum=0; // Результат поиска наблюдаем вне измеряемого цикла.
template<class F> double millis(F f) {
    const auto start=Clock::now(); f();
    return std::chrono::duration<double,std::milli>(Clock::now()-start).count();
}
struct Result { double insert=0, search=0; int height=0; };
template<class Tree,class Key>
// Повторяем опыт пять раз на новых деревьях и берём медиану измерений.
Result measure(const std::vector<Key>& input,const std::vector<Key>& queries) {
    std::vector<double> insertion,search;
    Result result;
    for (int repeat=0; repeat<5; ++repeat) {
        Tree t;
        insertion.push_back(millis([&]{ for (const auto& k : input) t.insert(k); }));
        std::size_t found=0;
        search.push_back(millis([&]{ for (const auto& k : queries) found+=t.search(k); }));
        checksum=checksum+found;
        if (found!=input.size() || t.size()!=input.size()) throw std::runtime_error("Benchmark result mismatch");
        if constexpr (!std::is_same_v<Tree,lab10::Trie>) result.height=t.height();
    }
    std::sort(insertion.begin(),insertion.end()); std::sort(search.begin(),search.end());
    result.insert=insertion[2]; result.search=search[2];
    return result;
}
// Записываем число шестью буквами в системе счисления с основанием 26.
std::string word(int key) {
    std::string s(6,'a');
    for (int i=5; i>=0; --i) { s[static_cast<std::size_t>(i)]=static_cast<char>('a'+key%26); key/=26; }
    return s;
}
// Все структуры получают одинаковые ключи и запросы для сравнения времени.
void benchmark() {
    std::mt19937 rng(1008);
    std::cout << "\nNUMERIC BENCHMARK: median of 5, milliseconds, N inserts / 2N searches\n"
              << "order N BST_insert AVL_insert BST_search AVL_search BST_h AVL_h\n";
    for (bool sorted : {false,true}) for (int n : {1000,5000,10000}) {
        std::vector<int> input(static_cast<std::size_t>(n)),queries(static_cast<std::size_t>(2*n));
        std::iota(input.begin(),input.end(),0); std::iota(queries.begin(),queries.end(),0);
        if (!sorted) std::shuffle(input.begin(),input.end(),rng);
        std::shuffle(queries.begin(),queries.end(),rng);
        auto b=measure<lab10::BST<int>>(input,queries);
        auto a=measure<lab10::AVLTree<int>>(input,queries);
        std::cout << (sorted?"sorted ":"random ") << n << ' ' << b.insert << ' ' << a.insert
                  << ' ' << b.search << ' ' << a.search << ' ' << b.height << ' ' << a.height << '\n';
    }
    std::cout << "\nSTRING BENCHMARK: 6 lowercase letters, same method\n"
              << "order N BST_insert AVL_insert Trie_insert BST_search AVL_search Trie_search\n";
    for (bool sorted : {false,true}) for (int n : {1000,5000,10000}) {
        std::vector<std::string> input,queries;
        for (int i=0; i<n; ++i) input.push_back(word(i));
        for (int i=0; i<2*n; ++i) queries.push_back(word(i));
        if (!sorted) std::shuffle(input.begin(),input.end(),rng);
        std::shuffle(queries.begin(),queries.end(),rng);
        auto b=measure<lab10::BST<std::string>>(input,queries);
        auto a=measure<lab10::AVLTree<std::string>>(input,queries);
        auto t=measure<lab10::Trie>(input,queries);
        std::cout << (sorted?"sorted ":"random ") << n << ' ' << b.insert << ' ' << a.insert
                  << ' ' << t.insert << ' ' << b.search << ' ' << a.search << ' ' << t.search << '\n';
    }
    std::cout << "Checksum: " << checksum << '\n';
}
template<class T> void show(const std::vector<T>& values) {
    for (const auto& x : values) std::cout << x << ' ';
    std::cout << '\n';
}
// Демонстрационный вход создаётся во временной папке, затем удаляется.
// Поэтому к сдаваемой работе не нужны отдельные текстовые файлы.
class DemoFile {
public:
    std::filesystem::path path=std::filesystem::temp_directory_path()/
        ("lab10-dictionary-"+std::to_string(Clock::now().time_since_epoch().count())+".txt");
    DemoFile() {
        std::ofstream out(path,std::ios::binary);
        out << "cat car dog cart catfish cat\nBAD cat! apple apply\n";
        out.close();
        if (!out) throw std::runtime_error("Cannot create demo dictionary");
    }
    ~DemoFile() { std::error_code ec; std::filesystem::remove(path,ec); }
};
// Показываем четыре типа поворотов, операции AVL и работу словаря Trie.
void demo(const std::filesystem::path& dictionary) {
    using lab10::AVLTree;
    std::cout << "AVL ROTATIONS\n";
    const char* names[]={"LL (right)","RR (left)","LR (left-right)","RL (right-left)"};
    int i=0;
    for (const auto& keys : std::vector<std::vector<int>>{{30,20,10},{10,20,30},{30,10,20},{10,30,20}}) {
        AVLTree<int> t; for (int k : keys) t.insert(k);
        std::cout << names[i++] << ": input "; show(keys); t.print(std::cout);
    }
    std::cout << "\nAVL OPERATIONS\nInput: 10 20 30 40 50 25\n";
    AVLTree<int> t; for (int k : {10,20,30,40,50,25}) t.insert(k);
    t.print(std::cout);
    std::cout << "In-order: "; show(t.inOrder());
    std::cout << "search(25): " << t.search(25) << "; search(99): " << t.search(99)
              << "\nLCA(10,25): " << *t.lca(10,25) << "; LCA(25,50): " << *t.lca(25,50)
              << "; LCA(10,99) exists: " << t.lca(10,99).has_value() << '\n';
    for (int k : {10,40,30}) {
        std::cout << "Remove " << k << ": " << t.remove(k) << "; valid: " << t.valid() << '\n';
        t.print(std::cout);
    }
    std::cout << "\nTRIE FILE IMPORT\n";
    lab10::Trie trie; auto stats=trie.importFile(dictionary);
    std::cout << "Added: " << stats.added << "; duplicates: " << stats.duplicates
              << "; rejected: " << stats.rejected << '\n';
    std::cout << "All words: "; show(trie.wordsByPrefix(""));
    std::cout << "search(cat): " << trie.search("cat") << "; search(ca): " << trie.search("ca")
              << "; startsWith(ca): " << trie.startsWith("ca") << '\n';
    std::cout << "Prefix ca: "; show(trie.wordsByPrefix("ca"));
    std::cout << "remove(car): " << trie.remove("car") << "; search(cart): " << trie.search("cart") << '\n';
    std::cout << "remove(catfish): " << trie.remove("catfish") << "; search(cat): " << trie.search("cat") << '\n';
    std::cout << "After removal: "; show(trie.wordsByPrefix(""));
}
}
// Аргументы выбирают проверку, импорт словаря или полную демонстрацию.
int main(int argc,char** argv) {
    try {
        std::cout << std::boolalpha << std::fixed << std::setprecision(3);
        if (argc==2 && std::string(argv[1])=="--test") {
            runTests(); std::cout << "All tests passed: 4 rotations, 5040 permutations, 10000 AVL / 5000 Trie random operations.\n";
            return 0;
        }
        if (argc==3 && std::string(argv[1])=="--import") { demo(std::filesystem::u8path(argv[2])); return 0; }
        if (argc!=1) { std::cerr << "Usage: lab10 [--test | --import dictionary_path]\n"; return 2; }
        runTests(); std::cout << "All tests passed.\n";
        DemoFile file; demo(file.path); benchmark();
        return 0;
    } catch (const std::exception& e) { std::cerr << "Error: " << e.what() << '\n'; return 1; }
}
