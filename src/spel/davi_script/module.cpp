// The symbols of a compiled script (.dso) together. The original has no path of this file; its name
// and all the names in it are ours.
#include "log.h"
#include "module.h"
#include "stream.h"

// The version of the compiler that this runtime belongs to.
const int COMPILER_VERSION = 11;

// The linker kept one empty function for this and others, at 0x004b80b0. That it stands here is a
// guess: the constructor of ScriptModule only matches when it is not the first function of its file.
void ScriptSymbolList::Unk0x004b80b0()
{
}

// FUNCTION: SPEL 0x004a40a0
ScriptModule::ScriptModule(std::istream& in) : ScriptSymbol(TAG_PROGRAM)
{
    Load(in);
}

// FUNCTION: SPEL 0x004a4210
ScriptModule::~ScriptModule()
{
}

// FUNCTION: SPEL 0x004a42b0
void ScriptModule::Write(std::ostream& out) const
{
    WriteInt(out, m_version);
    out.write((char*)&m_compileTime, sizeof(m_compileTime));
    m_classes.Write(out);
    m_globals.Write(out);
    m_functions.Write(out);
}

// FUNCTION: SPEL 0x004a4300
void ScriptModule::Load(std::istream& in)
{
    ScriptLinks links;
    ReadInt(in, m_version);
    LogScript("Compiler version: %d\n", m_version);
    in.read((char*)&m_compileTime, sizeof(m_compileTime));
    LogScript("Compilation time: %s\n", ctime(&m_compileTime));
    if (m_version != COMPILER_VERSION)
        throw FormatScriptText("Davi-script fatal error: runtimelib version (%d) differs from objectfile version(%d)",
                           COMPILER_VERSION, m_version);
    m_classes.Read(in, links, this);
    m_globals.Read(in, links, this);
    m_functions.Read(in, links, this);
    links.Resolve(this);
}

// FUNCTION: SPEL 0x004a4400
std::ostream& ScriptModule::Print(std::ostream& out) const
{
    out << "\nCompilationtime " << ctime(&m_compileTime) << "\n";
    out << "Compiler version " << m_version / 100 << "." << m_version % 100 / 10 << "." << m_version % 10 << "\n";
    out << "\nClasses:\n" << m_classes << "\n";
    out << "\nGlobal funcs:\n" << m_functions << "\n";
    out << "\nGlobals:\n" << m_globals << "\n";
    return out << std::flush;
}

// FUNCTION: SPEL 0x004a4590
ScriptClass* ScriptModule::FindClass(const std::string& name) const
{
    return (ScriptClass*)m_classes.Find(name);
}

// FUNCTION: SPEL 0x004a45a0
ScriptFunction* ScriptModule::FindFunction(const std::string& name) const
{
    return (ScriptFunction*)m_functions.Find(name);
}

// SYNTHETIC: SPEL 0x004a4840
// $CRT_CPP_Initializer
