#ifndef SCOPE_H
#define SCOPE_H

#include <string>
#include <unordered_map>
#include <vector>
#include <memory>
#include "base_lexer.h"

using namespace std;
enum class SymbolType {
    VARIABLE,
    FUNCTION,
    PARAMETER
};

struct Symbol {
    string name;
    SymbolType type;
    TokenType dataType; // For type checking later (T_INT, T_FLOAT, etc.)
    
    // Default constructor
    Symbol() : name(""), type(SymbolType::VARIABLE), dataType(T_INT) {}
    
    // Parameterized constructor
    Symbol(const  string& n, SymbolType t, TokenType dt = T_INT) 
        : name(n), type(t), dataType(dt) {}
};

class Scope {
private:
    unordered_map< string, Symbol> symbols;
    Scope* parent;
     string scopeName;
    int level;

public:
    Scope(Scope* p = nullptr, const  string& name = "");
    bool addSymbol(const  string& name, SymbolType type, TokenType dataType = T_INT);
    Symbol* lookup(const  string& name);
    const Symbol* lookup(const  string& name) const;
    Symbol* lookupCurrent(const  string& name);
    const Symbol* lookupCurrent(const  string& name) const;
    Scope* getParent() const { return parent; }
    int getLevel() const { return level; }
    const  string& getName() const { return scopeName; }
    const  unordered_map< string, Symbol>& getSymbols() const { return symbols; }
};

class ScopeStack {
private:
    vector< unique_ptr<Scope>> scopes;
    Scope* current;

public:
    ScopeStack();
    ~ScopeStack();
    
    void enterScope(const  string& name = "");
    void exitScope();
    bool addSymbol(const  string& name, SymbolType type, TokenType dataType = T_INT);
    Symbol* lookup(const  string& name);
    const Symbol* lookup(const  string& name) const;
    Symbol* lookupCurrent(const  string& name);
    const Symbol* lookupCurrent(const  string& name) const;
    Scope* getCurrentScope() const { return current; }
    bool isGlobalScope() const { return current && current->getLevel() == 0; }
};

#endif