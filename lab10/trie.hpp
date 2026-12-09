#pragma once
#include <array>
#include <filesystem>
#include <fstream>
#include <memory>
#include <stdexcept>
#include <string>
#include <vector>

namespace lab10 {
class Trie {
    // Ветви соответствуют буквам a-z, terminal отмечает конец отдельного слова.
    struct Node {
        std::array<std::unique_ptr<Node>,26> children{};
        bool terminal = false;
        bool empty() const {
            for (const auto& p : children) if (p) return false;
            return true;
        }
    };
    Node root_;
    std::size_t size_ = 0;
    static void check(const std::string& word) {
        if (word.size() > 256) throw std::invalid_argument("Word exceeds 256 characters");
        for (unsigned char ch : word)
            if (ch < 'a' || ch > 'z') throw std::invalid_argument("Expected lowercase ASCII a-z");
    }
    // Проходим по буквам; наличие пути ещё не означает наличие полного слова.
    const Node* find(const std::string& word) const {
        const Node* p = &root_;
        for (char ch : word) {
            p = p->children[static_cast<std::size_t>(ch-'a')].get();
            if (!p) return nullptr;
        }
        return p;
    }
    // Сначала снимаем признак конца слова, затем удаляем только ненужные ветви.
    static bool erase(Node& p, const std::string& word, std::size_t i) {
        if (i == word.size()) {
            if (!p.terminal) return false;
            p.terminal = false;
            return true;
        }
        auto& child = p.children[static_cast<std::size_t>(word[i]-'a')];
        if (!child || !erase(*child,word,i+1)) return false;
        if (!child->terminal && child->empty()) child.reset();
        return true;
    }
    // Обход детей по алфавиту формирует отсортированный список слов.
    static void collect(const Node& p, std::string& word, std::vector<std::string>& out) {
        if (p.terminal) out.push_back(word);
        for (std::size_t i = 0; i < 26; ++i) if (p.children[i]) {
            word.push_back(static_cast<char>('a'+i));
            collect(*p.children[i],word,out);
            word.pop_back();
        }
    }
public:
    struct ImportStats { std::size_t added=0, duplicates=0, rejected=0; };
    bool insert(const std::string& word) {
        check(word); // Проверяем всю строку до изменения дерева.
        Node* p = &root_;
        for (char ch : word) {
            auto& next = p->children[static_cast<std::size_t>(ch-'a')];
            if (!next) next = std::make_unique<Node>();
            p = next.get();
        }
        if (p->terminal) return false;
        p->terminal = true; ++size_;
        return true;
    }
    bool search(const std::string& word) const {
        check(word); const Node* p = find(word);
        return p && p->terminal;
    }
    // Для префикса достаточно существования пути, независимо от terminal.
    bool startsWith(const std::string& prefix) const {
        check(prefix); return find(prefix) != nullptr;
    }
    bool remove(const std::string& word) {
        check(word); bool removed = erase(root_,word,0);
        if (removed) --size_;
        return removed;
    }
    // Находим узел префикса и собираем только его поддерево.
    std::vector<std::string> wordsByPrefix(std::string prefix) const {
        check(prefix); std::vector<std::string> result;
        const Node* p = find(prefix);
        if (p) collect(*p,prefix,result);
        return result;
    }
    std::size_t size() const { return size_; }
    // Неверные слова учитываем отдельно; корректные слова продолжаем загружать.
    ImportStats importStream(std::istream& in) {
        ImportStats stats;
        std::string word;
        bool first = true;
        while (in >> word) {
            // UTF-8 BOM допустим только в начале файла.
            if (first && word.compare(0,3,"\xEF\xBB\xBF") == 0) word.erase(0,3);
            first = false;
            if (word.empty()) continue;
            try {
                if (insert(word)) ++stats.added; else ++stats.duplicates;
            } catch (const std::invalid_argument&) { ++stats.rejected; }
        }
        if (in.bad() || (in.fail() && !in.eof())) throw std::runtime_error("Dictionary read failed");
        return stats;
    }
    ImportStats importFile(const std::filesystem::path& path) {
        std::ifstream in(path,std::ios::binary);
        if (!in) throw std::runtime_error("Cannot open dictionary file");
        return importStream(in);
    }
};
} // namespace lab10
