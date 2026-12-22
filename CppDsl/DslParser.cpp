/*****************************************************************************

Dsl.cpp

******************************************************************************/
#include "DslParser.h"
#include "DslUtility.h"
#include "SourceCodeScript.h"
#include "tsnprintf.h"
#include <algorithm>
#include <memory>
#include <utility>

#if defined(__LINUX__)
#include <ctype.h>
#endif

#define GET_PRODUCTION_NAME    SlkGetProductionName
#define GET_SYMBOL_NAME        SlkGetSymbolName

namespace DslParser
{
    namespace
    {
        template<class T>
        struct PtrArrayDeleter
        {
            IDslStringAndObjectBuffer& buffer;
            int capacity;

            void operator()(T** ptr) const
            {
                buffer.DeletePtrArray(static_cast<void**>(static_cast<void*>(ptr)), capacity);
            }
        };

        template<class T>
        void ReleasePtrArray(IDslStringAndObjectBuffer& buffer, T**& ptr, int& capacity)
        {
            if (ptr) {
                PtrArrayDeleter<T>{buffer, capacity}(std::exchange(ptr, nullptr));
            }
            capacity = 0;
        }

        template<class T>
        bool ReplacePtrArray(IDslStringAndObjectBuffer& buffer, T**& ptr, int& capacity,
            T* const* source, int count, int newCapacity)
        {
            if (newCapacity <= 0 || count < 0 || count > newCapacity || (count > 0 && !source))
                return false;
            std::unique_ptr<T*[], PtrArrayDeleter<T>> replacement(
                static_cast<T**>(static_cast<void*>(buffer.NewPtrArray(newCapacity))), {buffer, newCapacity});
            if (!replacement)
                return false;
            if (count > 0)
                std::copy_n(source, count, replacement.get());
            std::fill_n(replacement.get() + count, newCapacity - count, nullptr);
            ReleasePtrArray(buffer, ptr, capacity);
            ptr = replacement.release();
            capacity = newCapacity;
            return true;
        }

        template<class T>
        void PreparePtrArray(IDslStringAndObjectBuffer& buffer, T**& ptr, int count, int& capacity,
            int initialCapacity, int maxDelta, int maxCapacity)
        {
            if (count < capacity || capacity >= maxCapacity)
                return;
            const int delta = capacity == 0 ? initialCapacity : std::min(capacity, maxDelta);
            if (delta <= maxCapacity - capacity)
                ReplacePtrArray(buffer, ptr, capacity, ptr, count, capacity + delta);
        }

        void CopyCommentArray(IDslStringAndObjectBuffer& buffer, const char**& dest, int& destCount,
            int& destCapacity, const char* const* source, int sourceCount, int sourceCapacity)
        {
            if (sourceCapacity == 0) {
                ReleasePtrArray(buffer, dest, destCapacity);
                destCount = 0;
            }
            else if (ReplacePtrArray(buffer, dest, destCapacity, source, sourceCount, sourceCapacity)) {
                destCount = sourceCount;
            }
        }
    }

    ISyntaxComponent::ISyntaxComponent(int syntaxType) :m_SyntaxType(syntaxType), m_Separator(IDslSyntaxCommon::SEPARATOR_NOTHING)
    {
    }
    ISyntaxComponent::~ISyntaxComponent()
    {
    }
    void ISyntaxComponent::CopyFrom(const ISyntaxComponent& other)
    {
        m_Separator = other.m_Separator;
        auto* buffer = GetBuffer();
        auto* dest = GetCommentsInfo();
        const auto* source = other.GetCommentsInfo();
        if (buffer && dest && source && dest != source) {
            CopyCommentArray(*buffer, dest->m_FirstComments, dest->m_FirstCommentNum, dest->m_FirstCommentSpace,
                source->m_FirstComments, source->m_FirstCommentNum, source->m_FirstCommentSpace);
            CopyCommentArray(*buffer, dest->m_LastComments, dest->m_LastCommentNum, dest->m_LastCommentSpace,
                source->m_LastComments, source->m_LastCommentNum, source->m_LastCommentSpace);
        }
    }
    void ISyntaxComponent::PrepareFirstComments()
    {
        auto* buffer = GetBuffer();
        auto* comments = GetCommentsInfo();
        if (buffer && comments && comments->m_FirstCommentNum >= comments->m_FirstCommentSpace) {
            ReplacePtrArray(*buffer, comments->m_FirstComments, comments->m_FirstCommentSpace,
                comments->m_FirstComments, comments->m_FirstCommentNum, comments->m_FirstCommentSpace + DELTA_COMMENT);
        }
    }
    void ISyntaxComponent::ReleaseFirstComments(IDslStringAndObjectBuffer* pBuffer, SyntaxComponentCommentsInfo* pCommentsInfo)
    {
        if (pBuffer && pCommentsInfo)
            ReleasePtrArray(*pBuffer, pCommentsInfo->m_FirstComments, pCommentsInfo->m_FirstCommentSpace);
    }
    void ISyntaxComponent::PrepareLastComments()
    {
        auto* buffer = GetBuffer();
        auto* comments = GetCommentsInfo();
        if (buffer && comments && comments->m_LastCommentNum >= comments->m_LastCommentSpace) {
            ReplacePtrArray(*buffer, comments->m_LastComments, comments->m_LastCommentSpace,
                comments->m_LastComments, comments->m_LastCommentNum, comments->m_LastCommentSpace + DELTA_COMMENT);
        }
    }
    void ISyntaxComponent::ReleaseLastComments(IDslStringAndObjectBuffer* pBuffer, SyntaxComponentCommentsInfo* pCommentsInfo)
    {
        if (pBuffer && pCommentsInfo)
            ReleasePtrArray(*pBuffer, pCommentsInfo->m_LastComments, pCommentsInfo->m_LastCommentSpace);
    }
    //------------------------------------------------------------------------------------------------------
    int ValueData::IsValid()const
    {
        if (m_Type == VALUE_TYPE_FUNCTION) {
            if (0 != m_FunctionVal)
                return m_FunctionVal->IsValid();
            else
                return FALSE;
        }
        return HaveId();
    }
    int ValueData::GetIdType()const
    {
        if (m_Type == VALUE_TYPE_FUNCTION) {
            if (0 != m_FunctionVal)
                return m_FunctionVal->GetIdType();
            else
                return VALUE_TYPE_IDENTIFIER;
        }
        return m_Type;
    }
    const char* ValueData::GetId()const
    {
        if (m_Type == VALUE_TYPE_FUNCTION) {
            if (0 != m_FunctionVal)
                return m_FunctionVal->GetId();
            else
                return "";
        }
        if (m_StringVal)
            return m_StringVal;
        return "";
    }
    int ValueData::GetLine()const
    {
        if (m_Type == VALUE_TYPE_FUNCTION) {
            if (0 != m_FunctionVal)
                return m_FunctionVal->GetLine();
            else
                return m_Line;
        }
        return m_Line;
    }
    int ValueData::HaveId()const
    {
        if (m_Type == VALUE_TYPE_FUNCTION) {
            if (0 != m_FunctionVal)
                return m_FunctionVal->HaveId();
            else
                return FALSE;
        }
        return (0 != m_StringVal && m_StringVal[0] ? TRUE : FALSE) | (m_Type != VALUE_TYPE_IDENTIFIER ? TRUE : FALSE);
    }
    //------------------------------------------------------------------------------------------------------
    static int CalcCapacity(int need, int max_delta)
    {
        if (need <= 0) {
            return 0;
        }
        else if (need < max_delta) {
            int v = max_delta;
            int v_div_2 = v / 2;
            while (need <= v_div_2) {
                v = v_div_2;
                v_div_2 /= 2;
            }
            need = v;
        }
        else {
            int mod = need % max_delta;
            if (mod != 0) {
                need += max_delta - mod;
            }
        }
        return need;
    }
    //------------------------------------------------------------------------------------------------------
    FunctionData::FunctionData(IDslStringAndObjectBuffer& buffer) :ValueOrFunctionData(ISyntaxComponent::TYPE_FUNCTION),
        m_Buffer(buffer),
        m_Params(0),
        m_ParamNum(0),
        m_ParamSpace(0),
        m_ParamClass(PARAM_CLASS_NOTHING)
    {
        if (DslOptions::DontLoadComments()) {
            m_pCommentsInfo = 0;
        }
        else {
            m_pCommentsInfo = buffer.NewFunctionCommentsInfo();
        }

        const DslOptions& options = buffer.GetOptions();
        m_MaxParamNum = options.GetMaxParamNum();
    }

    FunctionData::~FunctionData()
    {
        ReleaseParams();
        ReleaseComments();
        ReleaseFirstComments(&m_Buffer, m_pCommentsInfo);
        ReleaseLastComments(&m_Buffer, m_pCommentsInfo);
    }

    int FunctionData::GetLine()const
    {
        if(HaveId())
            return m_Name.GetLine();
        else {
            for (int ix = 0; ix < GetParamNum(); ++ix) {
                auto* p = GetParam(ix);
                if (nullptr != p) {
                    int line = p->GetLine();
                    if (line >= 0)
                        return line;
                }
            }
            return -1;
        }
    }

    ISyntaxComponent* FunctionData::GetNullSyntaxPtr()const
    {
        return m_Buffer.GetNullSyntaxPtr();
    }

    FunctionData* FunctionData::GetNullFunctionPtr()const
    {
        return m_Buffer.GetNullFunctionPtr();
    }

    void FunctionData::InitParamsCapacity(int c)
    {
        if (!m_Params && HaveParamOrStatement()) {
            const int maxDelta = HaveStatement() ? MAX_DELTA_FUNCTION_STATEMENT : MAX_DELTA_FUNCTION_PARAM;
            ReplacePtrArray(m_Buffer, m_Params, m_ParamSpace, m_Params, 0, CalcCapacity(c, maxDelta));
        }
    }

    void FunctionData::PrepareParams()
    {
        if (!HaveParamOrStatement())
            return;
        const int maxDelta = HaveStatement() ? MAX_DELTA_FUNCTION_STATEMENT : MAX_DELTA_FUNCTION_PARAM;
        PreparePtrArray(m_Buffer, m_Params, m_ParamNum, m_ParamSpace, INIT_FUNCTION_PARAM, maxDelta, m_MaxParamNum);
    }

    void FunctionData::ReleaseParams()
    {
        ReleasePtrArray(m_Buffer, m_Params, m_ParamSpace);
    }

    void FunctionData::PrepareComments()
    {
        auto* comments = m_pCommentsInfo;
        if (comments && comments->m_CommentNum >= comments->m_CommentSpace) {
            ReplacePtrArray(m_Buffer, comments->m_Comments, comments->m_CommentSpace,
                comments->m_Comments, comments->m_CommentNum, comments->m_CommentSpace + DELTA_COMMENT);
        }
    }

    void FunctionData::ReleaseComments()
    {
        if (m_pCommentsInfo)
            ReleasePtrArray(m_Buffer, m_pCommentsInfo->m_Comments, m_pCommentsInfo->m_CommentSpace);
    }

    StatementData::StatementData(IDslStringAndObjectBuffer& buffer) :ISyntaxComponent(ISyntaxComponent::TYPE_STATEMENT),
        m_Buffer(buffer),
        m_ValueOrFunctions(0),
        m_ValueOrFunctionNum(0),
        m_ValueOrFunctionSpace(0)
    {
        if (DslOptions::DontLoadComments()) {
            m_pCommentsInfo = 0;
        }
        else {
            m_pCommentsInfo = buffer.NewSyntaxComponentCommentsInfo();
        }

        const DslOptions& options = buffer.GetOptions();
        m_MaxValueOrFunctionNum = options.GetMaxFunctionDimensionNum();
    }

    ValueOrFunctionData*& StatementData::GetNullValueOrFunctionPtrRef()const
    {
        return m_Buffer.GetNullValueOrFunctionPtrRef();
    }

    int StatementData::GetLine()const
    {
        for (int ix = 0; ix < GetFunctionNum(); ++ix) {
            auto* p = GetFunction(ix);
            if (nullptr != p) {
                int line = p->GetLine();
                if (line >= 0)
                    return line;
            }
        }
        return -1;
    }

    void StatementData::InitFunctionsCapacity(int c)
    {
        if (!m_ValueOrFunctions) {
            ReplacePtrArray(m_Buffer, m_ValueOrFunctions, m_ValueOrFunctionSpace, m_ValueOrFunctions, 0,
                CalcCapacity(c, MAX_DELTA_STATEMENT_FUNCTION));
        }
    }

    void StatementData::PrepareFunctions()
    {
        PreparePtrArray(m_Buffer, m_ValueOrFunctions, m_ValueOrFunctionNum, m_ValueOrFunctionSpace,
            INIT_STATEMENT_FUNCTION, MAX_DELTA_STATEMENT_FUNCTION, m_MaxValueOrFunctionNum);
    }

    void StatementData::ReleaseFunctions()
    {
        ReleasePtrArray(m_Buffer, m_ValueOrFunctions, m_ValueOrFunctionSpace);
    }

    bool DslFile::Mac2Unix(char* buf, int len)
    {
        return DslParser::Mac2Unix(buf, len);
    }

    const char* DslFile::SkipUtf8Bom(const char* buf, int len)
    {
        return DslParser::SkipUtf8Bom(buf, len);
    }

    DslFile::DslFile(IDslStringAndObjectBuffer& buffer) :m_Buffer(buffer), m_IsDebugInfoEnable(FALSE),
        m_DslInfos(nullptr), 
        m_NullableSyntaxEnabled(true),
        m_StringBeginDelimiter("\""),
        m_StringEndDelimiter("\""),
        m_ScriptBeginDelimiter("{:"),
        m_ScriptEndDelimiter(":}")
    {
        Init();
        ClearErrorInfo();
    }

    DslFile::~DslFile()
    {
        Release();
    }

    void DslFile::Reset()
    {
        Release();
        Init();
    }

    void DslFile::Parse(const char* buf)
    {
        DslParser::Parse(buf, *this);
    }

    void DslFile::Parse(IScriptSource& source)
    {
        DslParser::Parse(source, *this);
    }

    void DslFile::ParseGpp(const char* buf)
    {
        int len = 0;
        DslParser::ParseGpp(buf, *this, 0, 0, 0, len);
    }

    void DslFile::ParseGpp(const char* buf, const char* beginDelim, const char* endDelim)
    {
        int len = 0;
        DslParser::ParseGpp(buf, *this, beginDelim, endDelim, 0, len);
    }

    void DslFile::ParseGpp(const char* buf, const char* beginDelim, const char* endDelim, char* gppBuf, int& len)
    {
        DslParser::ParseGpp(buf, *this, beginDelim, endDelim, gppBuf, len);
    }

    void DslFile::AddDslInfo(ISyntaxComponent* p)
    {
        if (nullptr == p || m_DslInfoNum < 0 || m_DslInfoNum >= m_MaxDslInfoNum)
            return;
        PrepareDslInfos();
        if (nullptr == m_DslInfos || m_DslInfoNum >= m_DslInfoSpace)
            return;
        m_DslInfos[m_DslInfoNum] = p;
        ++m_DslInfoNum;
    }

    void DslFile::PrepareDslInfos()
    {
        PreparePtrArray(m_Buffer, m_DslInfos, m_DslInfoNum, m_DslInfoSpace,
            INIT_DSL_INFO, MAX_DELTA_DSL_INFO, m_MaxDslInfoNum);
    }
    void DslFile::ReleaseDslInfos()
    {
        ReleasePtrArray(m_Buffer, m_DslInfos, m_DslInfoSpace);
    }

    void DslFile::LoadBinaryCode(const char* buffer, int bufferSize, std::vector<const char*>& reuseKeyBuffer, std::vector<const char*>& reuseIdBuffer)
    {
        DslFileReadWrite::readBinary(*this, buffer, bufferSize, reuseKeyBuffer, reuseIdBuffer);
    }
    void DslFile::SaveBinaryFile(FILE* fp) const
    {
#if FULL_VERSION
        DslFileReadWrite::writeBinary(fp, *this);
#endif
    }

    void DslFile::SetNullableSyntax(bool enabled)
    {
        m_NullableSyntaxEnabled = enabled;
    }
    void DslFile::SetStringDelimiter(const char* begin, const char* end)
    {
        m_StringBeginDelimiter = begin;
        m_StringEndDelimiter = end;
    }
    void DslFile::SetScriptDelimiter(const char* begin, const char* end)
    {
        m_ScriptBeginDelimiter = begin;
        m_ScriptEndDelimiter = end;
    }

    void DslFile::Init()
    {
        m_DslInfos = 0;
        m_DslInfoNum = 0;
        m_DslInfoSpace = 0;
        m_MaxDslInfoNum = m_Buffer.GetOptions().GetMaxDslInfoNum();
    }
    void DslFile::Release()
    {
        ReleaseDslInfos();
    }

    void DslFile::ClearErrorInfo()
    {
        m_HasError = FALSE;
        m_ErrorNum = 0;
        m_Buffer.ZeroErrorInfoBuffer();
    }
    void DslFile::AddError(const char* error)
    {
        char* p = NewErrorInfo();
        if (p)
            tsnprintf(p, m_Buffer.GetSingleErrorInfoCapacity(), "%s", error);
    }
    //------------------------------------------------------------------------------------------------------------------------------------
    void ISyntaxComponent::WriteFirstCommentsToFile(FILE* fp, int indent, int firstLineNoIndent) const
    {
#if FULL_VERSION
        DslFileReadWrite::WriteFirstCommentsToFile(fp, indent, firstLineNoIndent, *this);
#endif
    }
    void ISyntaxComponent::WriteLastCommentsToFile(FILE* fp, int indent, int isLastOfStatement) const
    {
#if FULL_VERSION
        DslFileReadWrite::WriteLastCommentsToFile(fp, indent, isLastOfStatement, *this);
#endif
    }
    void ValueData::WriteToFile(FILE* fp, int indent, int firstLineNoIndent, int isLastOfStatement, const DelimiterInfo& delim)const
    {
#if FULL_VERSION
        DslFileReadWrite::WriteValueToFile(fp, indent, firstLineNoIndent, isLastOfStatement, delim, *this);
#endif
    }
    void FunctionData::WriteToFile(FILE* fp, int indent, int firstLineNoIndent, int isLastOfStatement, const DelimiterInfo& delim)const
    {
#if FULL_VERSION
        DslFileReadWrite::WriteFunctionToFile(fp, indent, firstLineNoIndent, isLastOfStatement, delim, *this);
#endif
    }
    void StatementData::WriteToFile(FILE* fp, int indent, int firstLineNoIndent, int isLastOfStatement, const DelimiterInfo& delim)const
    {
#if FULL_VERSION
        DslFileReadWrite::WriteStatementToFile(fp, indent, firstLineNoIndent, isLastOfStatement, delim, *this);
#endif
    }
    void DslFile::WriteToFile(FILE* fp, int indent)const
    {
#if FULL_VERSION
        DslFileReadWrite::WriteDslToFile(fp, indent, *this);
#endif
    }
    //------------------------------------------------------------------------------------------------------------------------------------
    
}