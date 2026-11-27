#include "Translator.h"
#include "ConfigLangLexer.h"
#include "ConfigLangParser.h"
#include "ConfigLangBaseVisitor.h"
#include <antlr4-runtime.h>
#include <sstream>
#include <cmath>

using namespace antlr4;

namespace {

class ConfigVisitor : public ConfigLangBaseVisitor {
public:
    explicit ConfigVisitor(std::map<std::string, Value>& consts)
        : consts_(consts) {}

    std::map<std::string, Value> globals;

    antlrcpp::Any visitProgram(ConfigLangParser::ProgramContext* ctx) override {
        for (auto* st : ctx->statement()) {
            if (st->constDecl()) {
                auto* d = st->constDecl();
                std::string name = d->ID()->getText();
                Value v = visitValue(d->value()).as<Value>();
                consts_[name] = v;
                globals[name] = v;
            } else if (st->exprStmt()) {
                auto* e = st->exprStmt();
                Value v = visitEvalExpr(e->expr()).as<Value>();
                globals["__last__"] = v;
            }
        }
        return globals;
    }

    antlrcpp::Any visitValue(ConfigLangParser::ValueContext* ctx) override {
        if (ctx->NUMBER()) {
            return Value(std::stod(ctx->NUMBER()->getText()));
        }
        if (ctx->STRING()) {
            std::string raw = ctx->STRING()->getText();
            return Value(raw.substr(2, raw.size() - 4));
        }
        if (ctx->array()) return visitArray(ctx->array());
        if (ctx->dict())  return visitDict(ctx->dict());
        if (ctx->evalExpr()) return visitEvalExpr(ctx->evalExpr());
        throw TranslationError("bad value", ctx->getStart()->getLine(),
                               ctx->getStart()->getCharPositionInLine());
    }

    antlrcpp::Any visitArray(ConfigLangParser::ArrayContext* ctx) override {
        std::vector<Value> items;
        for (auto* v : ctx->value()) items.push_back(visitValue(v).as<Value>());
        return Value::makeArray(std::move(items));
    }

    antlrcpp::Any visitDict(ConfigLangParser::DictContext* ctx) override {
        std::map<std::string, Value> items;
        for (auto* p : ctx->pair()) {
            std::string key = p->ID()->getText();
            items[key] = visitValue(p->value()).as<Value>();
        }
        return Value::makeDict(std::move(items));
    }

    antlrcpp::Any visitEvalExpr(ConfigLangParser::EvalExprContext* ctx) override {
        std::vector<std::string> tokens;
        for (auto* it : ctx->evalItem()) {
            tokens.push_back(it->getText());
        }
        int line = ctx->getStart()->getLine();
        int col  = ctx->getStart()->getCharPositionInLine();
        return evalPostfix(tokens, line, col);
    }

private:
    std::map<std::string, Value>& consts_;

    Value evalPostfix(const std::vector<std::string>& tokens, int line, int col) {
        std::vector<Value> stack;
        for (const auto& t : tokens) {
            if (t == "+" || t == "-" || t == "*" || t == "mod") {
                if (stack.size() < 2)
                    throw TranslationError("stack underflow in eval", line, col);
                Value b = stack.back(); stack.pop_back();
                Value a = stack.back(); stack.pop_back();
                double r = applyBinary(a.asNumber(), b.asNumber(), t, line, col);
                stack.push_back(Value(r));
            } else {
                auto it = consts_.find(t);
                if (it != consts_.end()) {
                    stack.push_back(it->second);
                } else {
                    try {
                        size_t pos = 0;
                        double n = std::stod(t, &pos);
                        if (pos != t.size())
                            throw std::invalid_argument("bad");
                        stack.push_back(Value(n));
                    } catch (...) {
                        throw TranslationError("unknown identifier: " + t,
                                               line, col);
                    }
                }
            }
        }
        if (stack.size() != 1)
            throw TranslationError("eval expression must leave one value",
                                   line, col);
        return stack.back();
    }

    double applyBinary(double a, double b, const std::string& op,
                       int line, int col) {
        if (op == "+") return a + b;
        if (op == "-") return a - b;
        if (op == "*") return a * b;
        if (op == "mod") {
            if (b == 0.0)
                throw TranslationError("mod by zero", line, col);
            return std::fmod(a, b);
        }
        throw TranslationError("unknown operator: " + op, line, col);
    }
};

}

Translator::Result Translator::translate(const std::string& source) {
    Result res;
    try {
        ANTLRInputStream input(source);
        ConfigLangLexer lexer(&input);
        CommonTokenStream tokens(&lexer);
        ConfigLangParser parser(&tokens);

        lexer.removeErrorListeners();
        parser.removeErrorListeners();

        class ErrListener : public BaseErrorListener {
        public:
            std::string message;
            void syntaxError(Recognizer* /*r*/, Token* /*off*/,
                             size_t line, size_t col,
                             const std::string& msg,
                             std::exception_ptr /*e*/) override {
                if (message.empty()) {
                    message = "syntax error at " + std::to_string(line) +
                              ":" + std::to_string(col) + ": " + msg;
                }
            }
        };

        ErrListener lexErr, parErr;
        lexer.addErrorListener(&lexErr);
        parser.addErrorListener(&parErr);

        auto* tree = parser.program();
        if (!lexErr.message.empty()) {
            res.error = lexErr.message;
            return res;
        }
        if (!parErr.message.empty()) {
            res.error = parErr.message;
            return res;
        }

        ConfigVisitor visitor(constants_);
        auto globals = visitor.visitProgram(tree).as<std::map<std::string, Value>>();

        std::map<std::string, Value> out;
        for (const auto& [k, v] : globals) {
            if (k != "__last__") out[k] = v;
        }
        Value root = Value::makeDict(std::move(out));
        res.json = root.toJson();
        res.ok = true;
    } catch (const TranslationError& e) {
        res.error = e.what();
    } catch (const std::exception& e) {
        res.error = std::string("internal error: ") + e.what();
    }
    return res;
}