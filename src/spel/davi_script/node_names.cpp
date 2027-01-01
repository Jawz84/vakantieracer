// The names of the nodes of the tree that a script is parsed into. The original has no path of this
// file; its name and all the names in it are ours.
#include "node.h"

// The function only matches with the cast to the enum and with the default that does nothing.
// FUNCTION: SPEL 0x004abc20
std::string GetNodeName(int type)
{
    switch ((ScriptNodeType)type)
    {
    case NODE_STATEMENT_LIST:
        return "Node StmtList";
    case NODE_EMPTY:
        return "Node empty";
    case NODE_FOR:
        return "Node For";
    case NODE_DO:
        return "Node Do";
    case NODE_RETURN:
        return "Node Return";
    case NODE_IF:
        return "Node If";
    case NODE_WHILE:
        return "Node While";
    case NODE_ASSIGN:
        return "Node Assign";
    case NODE_CALL_STATEMENT:
        return "Node Stmt FuncCall";
    case NODE_UNARY:
        return "Node Unop";
    case NODE_BINARY:
        return "Node Binop";
    case NODE_CAST:
        return "Node Cast";
    case NODE_CONSTANT:
        return "Node Const";
    case NODE_CALL_EXPRESSION:
        return "Node expr Funccall";
    case NODE_LVALUE:
        return "Node lvalue";
    case NODE_VARIABLE:
        return "Node var";
    case NODE_DOT:
        return "Node dot";
    case NODE_EXPRESSION_LIST:
        return "Node exprlist";
    case NODE_CLASS_POINTER:
        return "Node classptr";
    default:
        break;
    }
    return "";
}

// SYNTHETIC: SPEL 0x004ac150
// $CRT_CPP_Initializer
