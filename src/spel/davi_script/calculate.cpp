// The operators on the values of a script.
// The original has no path of this file; its name and all the names in it are ours.
#include <math.h>

#include "instruction.h"

// What an operator makes of two values of the same type; void when the type does not have the operator.
// The brackets around the results look needless, but the function does not match without them.
// FUNCTION: SPEL 0x004a7bf0
ScriptValue ScriptValue::Calculate(ScriptType type, int operation, const ScriptValue& left, const ScriptValue& right)
{
    std::string leftText;
    std::string rightText;
    switch (type)
    {
    case SCRIPT_STRING:
        rightText = right.GetString();
        leftText = left.GetString();
        switch (operation)
        {
        case OPERATOR_ADD:
            return (leftText + rightText);
        case OPERATOR_GREATER_EQUAL:
            return (leftText >= rightText);
        case OPERATOR_LESS_EQUAL:
            return (leftText <= rightText);
        case OPERATOR_GREATER:
            return (leftText > rightText);
        case OPERATOR_LESS:
            return (leftText < rightText);
        case OPERATOR_EQUAL:
            return (leftText == rightText);
        case OPERATOR_NOT_EQUAL:
            return (leftText != rightText);
        }
        break;
    case SCRIPT_DOUBLE:
    {
        double rightNumber = right.GetDouble();
        double leftNumber = left.GetDouble();
        switch (operation)
        {
        case OPERATOR_ADD:
            return (leftNumber + rightNumber);
        case OPERATOR_MULTIPLY:
            return (leftNumber * rightNumber);
        case OPERATOR_SUBTRACT:
            return (leftNumber - rightNumber);
        case OPERATOR_DIVIDE:
            return (leftNumber / rightNumber);
        case OPERATOR_GREATER_EQUAL:
            return (leftNumber >= rightNumber);
        case OPERATOR_LESS_EQUAL:
            return (leftNumber <= rightNumber);
        case OPERATOR_GREATER:
            return (leftNumber > rightNumber);
        case OPERATOR_LESS:
            return (leftNumber < rightNumber);
        case OPERATOR_EQUAL:
            return (leftNumber == rightNumber);
        case OPERATOR_NOT_EQUAL:
            return (leftNumber != rightNumber);
        case OPERATOR_POWER:
            return (pow(leftNumber, rightNumber));
        case OPERATOR_MOD:
            return (leftNumber - (int)(leftNumber / rightNumber) * rightNumber);
        case OPERATOR_DIV:
            return ((int)(leftNumber / rightNumber));
        }
        break;
    }
    case SCRIPT_INT:
    {
        int rightNumber = right.GetInt();
        int leftNumber = left.GetInt();
        switch (operation)
        {
        case OPERATOR_ADD:
            return (leftNumber + rightNumber);
        case OPERATOR_MULTIPLY:
            return (leftNumber * rightNumber);
        case OPERATOR_SUBTRACT:
            return (leftNumber - rightNumber);
        case OPERATOR_DIVIDE:
            return (leftNumber / rightNumber);
        case OPERATOR_GREATER_EQUAL:
            return (leftNumber >= rightNumber);
        case OPERATOR_LESS_EQUAL:
            return (leftNumber <= rightNumber);
        case OPERATOR_GREATER:
            return (leftNumber > rightNumber);
        case OPERATOR_LESS:
            return (leftNumber < rightNumber);
        case OPERATOR_EQUAL:
            return (leftNumber == rightNumber);
        case OPERATOR_NOT_EQUAL:
            return (leftNumber != rightNumber);
        case OPERATOR_AND:
            return (leftNumber && rightNumber);
        case OPERATOR_OR:
            return (leftNumber || rightNumber);
        case OPERATOR_POWER:
            return ((int)pow((double)leftNumber, (double)rightNumber));
        case OPERATOR_MOD:
            return (leftNumber % rightNumber);
        case OPERATOR_DIV:
            return (leftNumber / rightNumber);
        }
        break;
    }
    }
    return ScriptValue();
}
