// The variables that can be read and changed in the console. The messages of the console call them
// RVar, RInt, RFloat and RFunc; the other names are ours. Defined in rvar.cpp, rint.cpp, rfloat.cpp,
// rfunc.cpp and rvars.cpp.
#ifndef RVAR_H
#define RVAR_H

#include "list.h"

#include <string>

// The console is packed.
#pragma pack(push, 1)

// VTABLE: SPEL 0x004e0854
class RVar
{
public:
    RVar();
    RVar(const std::string& name);
    virtual ~RVar();

    virtual float GetValue() = 0;
    virtual void SetValue(float value) = 0;

    const std::string& GetName() const;
    void SetName(const std::string& name);
    void SetUnk0x14();
    void ClearUnk0x14();
    bool StartsWith(const std::string& text) const;
    bool HasNameOf(const RVar* other) const;

private:
    std::string m_name;
    bool m_unk0x14;
};

// A kind of variable. It copies the variables that are added to the console.
// VTABLE: SPEL 0x004e08b8
class RVarType
{
public:
    RVarType() {}
    RVarType(const std::string& name);
    ~RVarType();

    virtual RVar* Create(const RVar* variable) = 0;
    virtual void Unk0x04() = 0;

    const std::string& GetName() const;
    void SetName(const std::string& name);

private:
    std::string m_name;
};

// VTABLE: SPEL 0x004e0830
class RFuncType : public RVarType
{
public:
    RFuncType() {}
    RFuncType(const std::string& name);

    virtual RVar* Create(const RVar* variable);
    virtual void Unk0x04();
};

// VTABLE: SPEL 0x004e0838
class RFloatType : public RVarType
{
public:
    RFloatType() {}
    RFloatType(const std::string& name);

    virtual RVar* Create(const RVar* variable);
    virtual void Unk0x04();
};

// VTABLE: SPEL 0x004e0840
class RIntType : public RVarType
{
public:
    RIntType() {}
    RIntType(const std::string& name);

    virtual RVar* Create(const RVar* variable);
    virtual void Unk0x04();
};

class RVars
{
public:
    RVars();
    ~RVars();

    bool Add(const RVar* variable, std::string type); // 0x0045a220

private:
    List<RVar*> m_variables;
    List<RVarType*> m_types;
};

#pragma pack(pop)

// SYNTHETIC: SPEL 0x00459c40
// ??_ERVar@@UAEPAXI@Z

// The compiler made one function of the same code of the three kinds.
// SYNTHETIC: SPEL 0x00459740
// ??1RFunc@@UAE@XZ

// SYNTHETIC: SPEL 0x00459e80
// ??_ERFunc@@UAEPAXI@Z

#endif
