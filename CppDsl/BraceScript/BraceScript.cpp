
#include "BraceScript.h"
#include <stdexcept>
#include <sstream>
#include <algorithm>
#include <limits>

#define BRACE_SCRIPT_INC
#include "BraceScript_Assignment.inl"

namespace Brace
{
    std::string BraceApiImplHelper::GenTempVarName()const
    {
        return std::string("_t_") + std::to_string(GenNextUniqueId());
    }
    FuncApiTypeInfo* BraceApiImplHelper::GetFuncApiTypeInfo(const std::string& name)const
    {
        return GetCodeStructure().GetFuncApiTypeInfo(name);
    }
    FuncInfo* BraceApiImplHelper::GetFuncInfo(const std::string& name)const
    {
        return GetCodeStructure().GetFuncInfo(name);
    }
    VarInfo* BraceApiImplHelper::GetGlobalVarInfo(const std::string& name)const
    {
        auto* info = GetCodeStructure().GlobalFuncInfo();
        if (nullptr == info)
            return nullptr;
        auto& varInfos = info->VarTypeInfos;
        auto it = varInfos.find(name);
        if (it != varInfos.end()) {
            return &(it->second);
        }
        return nullptr;
    }
    VarInfo* BraceApiImplHelper::GetVarInfo(const std::string& name)const
    {
        auto& interpreter = GetCodeStructure();
        auto* info = interpreter.CurFuncInfo();
        if (nullptr == info)
            return nullptr;
        std::string key;
        int level;
        auto it = interpreter.FindVariable(info, name, key, level);
        if (it != info->VarTypeInfos.end()) {
            return &(it->second);
        }
        return nullptr;
    }
    VarInfo* BraceApiImplHelper::GetConstInfo(int tok_type, const std::string& name)const
    {
        auto& interpreter = GetCodeStructure();
        auto* info = interpreter.GlobalFuncInfo();
        if (nullptr == info)
            return nullptr;
        auto& varInfos = info->VarTypeInfos;
        std::string key = interpreter.CalcConstKey(tok_type, name);
        auto it = varInfos.find(key);
        if (it != varInfos.end()) {
            return &(it->second);
        }
        return nullptr;
    }
    int BraceApiImplHelper::GetObjectTypeId(const DslData::ISyntaxComponent& typeSyntax)const
    {
        return GetCodeStructure().GetObjectTypeId(typeSyntax);
    }
    const char* BraceApiImplHelper::GetObjectTypeName(int objTypeId)const
    {
        return GetCodeStructure().GetObjectTypeName(objTypeId);
    }
    ParamTypeInfo BraceApiImplHelper::ParseParamTypeInfo(const DslData::ISyntaxComponent& syntax)const
    {
        return GetCodeStructure().ParseParamTypeInfo(syntax);
    }
    bool BraceApiImplHelper::CanAssign(int destType, int destObjTypeId, int srcType, int srcObjTypeId)const
    {
        return GetCodeStructure().CanAssign(destType, destObjTypeId, srcType, srcObjTypeId);
    }
    FuncInfo* BraceApiImplHelper::PushFuncInfo(const std::string& name)const
    {
        return GetCodeStructure().PushFuncInfo(name);
    }
    void BraceApiImplHelper::PopFuncInfo()const
    {
        GetCodeStructure().PopFuncInfo();
    }
    int BraceApiImplHelper::GenNextUniqueId()const
    {
        return GetCodeStructure().GenNextUniqueId();
    }
    int BraceApiImplHelper::CurBlockId()const
    {
        return GetCodeStructure().CurBlockId();
    }
    std::vector<int>& BraceApiImplHelper::CurBlockObjVars()const
    {
        return GetCodeStructure().CurBlockObjVars();
    }
    std::vector<Instruction>& BraceApiImplHelper::CurBasicBlock()const
    {
        return GetCodeStructure().CurBasicBlock();
    }
    void BraceApiImplHelper::PushBlock()const
    {
        GetCodeStructure().PushBlock();
    }
    void BraceApiImplHelper::PopBlock()const
    {
        GetCodeStructure().PopBlock();
    }
    int BraceApiImplHelper::AllocGlobalVariable(const std::string& name, int type, int objTypeId)const
    {
        return GetCodeStructure().AllocGlobalVariable(name, type, objTypeId);
    }
    int BraceApiImplHelper::AllocVariable(const std::string& name, int type, int objTypeId)const
    {
        return GetCodeStructure().AllocVariable(name, type, objTypeId);
    }
    int BraceApiImplHelper::AllocConst(int tok_type, const std::string& value, int& type, int& objTypeId)const
    {
        return GetCodeStructure().AllocConst(tok_type, value, type, objTypeId);
    }
    void BraceApiImplHelper::LogInfo(const std::string& msg)const
    {
        GetCodeStructure().LogInfo(msg);
    }
    void BraceApiImplHelper::LogWarn(const std::string& msg)const
    {
        GetCodeStructure().LogWarn(msg);
    }
    void BraceApiImplHelper::LogError(const std::string& msg)const
    {
        GetCodeStructure().LogError(msg);
    }
    void BraceApiImplHelper::AddSyntaxComponent(DslData::ISyntaxComponent* p)const
    {
        GetCodeStructure().AddSyntaxComponent(p);
    }
    void BraceApiImplHelper::AddApiInstance(IBraceApi* p)const
    {
        GetCodeStructure().AddApiInstance(p);
    }
    BraceApiExecutor BraceApiImplHelper::LoadHelper(const DslData::ISyntaxComponent& syntaxUnit, OperandLoadtimeInfo& resultInfo)const
    {
        return GetCodeStructure().Load(syntaxUnit, resultInfo);
    }

    FuncInfo* BraceApiImplHelper::GlobalFuncInfo()const
    {
        return GetCodeStructure().GlobalFuncInfo();
    }

    FuncInfo* BraceApiImplHelper::CurFuncInfo()const
    {
        return GetCodeStructure().CurFuncInfo();
    }
    AbstractBraceApi* BraceApiImplHelper::GetFailbackApi()const
    {
        return GetCodeStructure().GetFailbackApi();
    }
    const std::shared_ptr<void>& BraceApiImplHelper::GetContextObject()const
    {
        return GetCodeStructure().GetContextObject();
    }

    bool AbstractBraceApi::Load(const DslData::ISyntaxComponent& syntax, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor)
    {
        bool ret = false;
        auto* curFunc = CurFuncInfo();
        auto* failbackApi = GetFailbackApi();
        switch (syntax.GetSyntaxType()) {
        case DslData::ISyntaxComponent::TYPE_VALUE: {
            auto& valueData = static_cast<const DslData::ValueData&>(syntax);
            ret = LoadValue(*curFunc, valueData, resultInfo, executor);
            if (!ret && failbackApi) {
                ret = failbackApi->LoadValue(*curFunc, valueData, resultInfo, executor);
            }
            break;
        }
        case DslData::ISyntaxComponent::TYPE_FUNCTION: {
            auto& funcData = static_cast<const DslData::FunctionData&>(syntax);
            ret = LoadFunction(*curFunc, funcData, resultInfo, executor);
            if (!ret && failbackApi) {
                ret = failbackApi->LoadFunction(*curFunc, funcData, resultInfo, executor);
            }
            if (!ret && funcData.HaveParam()) {
                std::vector<OperandLoadtimeInfo> argLoadInfos;
                std::vector<BraceApiExecutor> args;
                int num = funcData.GetParamNum();
                for (int ix = 0; ix < num; ++ix) {
                    auto* param = funcData.GetParam(ix);
                    OperandLoadtimeInfo argLoadInfo;
                    auto p = LoadHelper(*param, argLoadInfo);
                    argLoadInfos.push_back(std::move(argLoadInfo));
                    args.push_back(std::move(p));
                }
                ret = LoadCall(*curFunc, funcData, argLoadInfos, args, resultInfo, executor);
                if (!ret && failbackApi) {
                    ret = failbackApi->LoadCall(*curFunc, funcData, argLoadInfos, args, resultInfo, executor);
                }
            }
            break;
        }
        case DslData::ISyntaxComponent::TYPE_STATEMENT: {
            auto& statementData = static_cast<const DslData::StatementData&>(syntax);
            ret = LoadStatement(*curFunc, statementData, resultInfo, executor);
            if (!ret && failbackApi) {
                ret = failbackApi->LoadStatement(*curFunc, statementData, resultInfo, executor);
            }
            break;
        }
        }
        return ret;
    }
    void BraceApiImplHelper::FreeObjVars(VariableInfo& vars, const std::vector<int>& objVars)
    {
        for (auto ix : objVars) {
            VarSetObject(vars, ix, nullptr);
        }
    }

    FunctionExecutor::FunctionExecutor(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter), m_Func(nullptr), m_Args(), m_ArgInfos(), m_ArgAssigns(), m_ResultInfo(), m_ResultAssign(nullptr), m_CodeExecutor(nullptr)
    {
    }
    void FunctionExecutor::Reset()
    {
        m_Func = nullptr;
        m_Args.clear();
        m_ArgInfos.clear();
        m_ArgAssigns.clear();
        m_ResultInfo = OperandLoadtimeInfo();
        m_ResultAssign = nullptr;

        m_CodeExecutor = nullptr;
    }
    void FunctionExecutor::Build(const FuncInfo& callerFunc, const std::string& func)
    {
        //fake a FunctionData, we only need funcname and line.
        DslData::FunctionData funcData;
        funcData.GetName().SetIdentifier(func);
        std::vector<BraceApiExecutor> args;
        std::vector<OperandLoadtimeInfo> argLoadInfos;
        OperandLoadtimeInfo resultInfo;
        auto* f = GetFuncInfo(func);
        if (nullptr == f)
            return;
        for (int ix = 0; ix < static_cast<int>(f->Params.size()); ++ix) {
            OperandLoadtimeInfo argInfo;
            argInfo.Type = f->Params[ix].Type;
            argInfo.ObjectTypeId = f->Params[ix].ObjectTypeId;
            argInfo.Name = GenTempVarName();
            argInfo.VarIndex = AllocVariable(argInfo.Name, argInfo.Type, argInfo.ObjectTypeId);
            args.push_back(nullptr);
            argLoadInfos.push_back(std::move(argInfo));
        }
        LoadCall(callerFunc, funcData, argLoadInfos, args, resultInfo, m_CodeExecutor);
    }
    bool FunctionExecutor::IsValid()const
    {
        return !m_CodeExecutor.isNull();
    }
    int FunctionExecutor::Run(BraceRuntime& runtime, VariableInfo& gvars, VariableInfo& lvars)const
    {
        if (!m_CodeExecutor.isNull())
            return m_CodeExecutor(runtime, gvars, lvars);
        return BRACE_FLOW_CONTROL_NORMAL;
    }
    int FunctionExecutor::GetArgCount()const
    {
        return static_cast<int>(m_ArgInfos.size());
    }
    const OperandRuntimeInfo* FunctionExecutor::ArgInfo(int ix) const
    {
        if (ix < 0 || ix >= static_cast<int>(m_ArgInfos.size()))
            return nullptr;
        return &m_ArgInfos[ix];
    }
    const OperandRuntimeInfo* FunctionExecutor::ResultInfo() const
    {
        return &m_ResultInfo;
    }
    bool FunctionExecutor::LoadCall(const FuncInfo& curFunc, const DslData::FunctionData& data, std::vector<OperandLoadtimeInfo>& argLoadInfos, std::vector<BraceApiExecutor>& args, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor)
    {
        const std::string& func = data.GetId();
        m_Func = GetFuncInfo(func);
        if (nullptr == m_Func) {
            std::stringstream ss;
            ss << "func " << func << " undefined, line " << data.GetLine();
            LogError(ss.str());
            return false;
        }
        std::swap(m_Args, args);
        for (auto&& argInfo : argLoadInfos) {
            m_ArgInfos.push_back(argInfo);
        }

        int num = static_cast<int>(m_ArgInfos.size());
        for (int ix = 0; ix < num; ++ix) {
            auto& argLoadInfo = argLoadInfos[ix];
            auto realArgType = argLoadInfo.GetLoadTimeRealType(curFunc);
            if (ix < static_cast<int>(m_Func->Params.size())) {
                auto& paramInfo = m_Func->Params[ix];
                if (paramInfo.IsRef) {
                    if (paramInfo.Type != realArgType.Type && paramInfo.ObjectTypeId != realArgType.ObjectTypeId) {
                        std::stringstream ss;
                        ss << "func arg " << ix << " dismatch error, line " << data.GetLine();
                        LogError(ss.str());
                    }
                }
                else {
                    if (!CanAssign(paramInfo.Type, paramInfo.ObjectTypeId, realArgType.Type, realArgType.ObjectTypeId)) {
                        std::stringstream ss;
                        ss << "func arg " << ix << " dismatch error, line " << data.GetLine();
                        LogError(ss.str());
                    }
                }
                auto ptr = GetVarAssignPtr(paramInfo.Type, paramInfo.IsRef, realArgType.Type, argLoadInfo.Type == BRACE_DATA_TYPE_REF);
                m_ArgAssigns.push_back(ptr);
            };
        }
        if (!resultInfo.IsTempVar && (resultInfo.Type == BRACE_DATA_TYPE_UNKNOWN || (resultInfo.Type == m_Func->RetValue.Type && resultInfo.ObjectTypeId == m_Func->RetValue.ObjectTypeId))) {
            if (resultInfo.VarIndex == INVALID_INDEX) {
                resultInfo.Type = m_Func->RetValue.Type;
                resultInfo.ObjectTypeId = m_Func->RetValue.ObjectTypeId;
                if (resultInfo.IsGlobal)
                    resultInfo.VarIndex = AllocGlobalVariable(resultInfo.Name, resultInfo.Type, resultInfo.ObjectTypeId);
                else
                    resultInfo.VarIndex = AllocVariable(resultInfo.Name, resultInfo.Type, resultInfo.ObjectTypeId);
            }
        }
        else {
            resultInfo.Type = m_Func->RetValue.Type;
            resultInfo.ObjectTypeId = m_Func->RetValue.ObjectTypeId;
            resultInfo.Name = GenTempVarName();
            resultInfo.VarIndex = AllocVariable(resultInfo.Name, resultInfo.Type, resultInfo.ObjectTypeId);
        }
        m_ResultAssign = GetVarAssignPtr(resultInfo.Type, false, m_Func->RetValue.Type, false);
        m_ResultInfo = resultInfo;
        executor.attach(this, &FunctionExecutor::Execute);
        return true;
    }
    int FunctionExecutor::Execute(BraceRuntime& runtime, VariableInfo& gvars, VariableInfo& lvars)const
    {
        //push args
        auto& lastVars = lvars;
        for (auto&& arg : m_Args) {
            if (!arg.isNull())
                arg(runtime, gvars, lvars);
        }
        //run curFunc
        int r = BRACE_FLOW_CONTROL_NORMAL;
        runtime.PushRuntimeStack(m_Func);
        auto& vars = *runtime.CurRuntimeVariables();
        for (int ix = 0; ix < static_cast<int>(m_ArgInfos.size()) && ix < static_cast<int>(m_ArgAssigns.size()); ++ix) {
            auto& destInfo = m_Func->Params[ix];
            auto& srcInfo = m_ArgInfos[ix];
            if (destInfo.IsRef) {
                if (srcInfo.Type == BRACE_DATA_TYPE_OBJECT) {

                    vars.ReferenceVars[destInfo.VarIndex] = ReferenceInfo::BuildFromRuntimeInfo(srcInfo, srcInfo.IsGlobal ? &gvars : &lastVars);
                }
                else {
                    vars.ReferenceVars[destInfo.VarIndex] = ReferenceInfo::BuildFromRuntimeInfo(srcInfo, srcInfo.IsGlobal ? &gvars : &lastVars);
                }
            }
            auto ptr = m_ArgAssigns[ix];
            (*ptr)(vars, destInfo.VarIndex, (srcInfo.IsGlobal ? gvars : lastVars), srcInfo.VarIndex);
        }
        for (auto&& p : m_Func->Codes) {
            r = p(runtime, gvars, vars);
            if (runtime.IsForceQuit())
                goto L_EXIT;
            switch (r) {
            case BRACE_FLOW_CONTROL_RETURN:
                r = BRACE_FLOW_CONTROL_NORMAL;
                goto L_EXIT;
            case BRACE_FLOW_CONTROL_EXCEPTION:
                goto L_EXIT;
            case BRACE_FLOW_CONTROL_EFFECT:
                break;
            }
        }
    L_EXIT:
        if (m_ResultAssign) {
            (*m_ResultAssign)((m_ResultInfo.IsGlobal ? gvars : lastVars), m_ResultInfo.VarIndex, vars, m_Func->RetValue.VarIndex);
        }
        for (auto&& sptr : vars.ObjectVars) {
            sptr = nullptr;
        }
        runtime.PopRuntimeStack();
        return r;
    }

    SimpleBraceApiBase::SimpleBraceApiBase(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter), m_Args(), m_ArgInfos(), m_ResultInfo()
    {
    }
    bool SimpleBraceApiBase::LoadCall(const FuncInfo& func, const DslData::FunctionData& data, std::vector<OperandLoadtimeInfo>& argLoadInfos, std::vector<BraceApiExecutor>& args, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor)
    {
        std::swap(m_Args, args);
        bool r = TypeInference(func, data, argLoadInfos, resultInfo);
        if (r) {
            for (auto&& argInfo : argLoadInfos) {
                m_ArgInfos.push_back(argInfo);
            }
            m_ResultInfo = resultInfo;
            executor.attach(this, &SimpleBraceApiBase::ExecuteImpl);
        }
        return r;
    }
    bool SimpleBraceApiBase::TypeInference(const FuncInfo& func, const DslData::FunctionData& data, const std::vector<OperandLoadtimeInfo>& argInfos, OperandLoadtimeInfo& resultInfo)
    {
        const std::string apiName = data.GetId();
        auto* p = GetFuncApiTypeInfo(apiName);
        if (nullptr != p) {
            int num = static_cast<int>(argInfos.size());
            for (int ix = 0; ix < num; ++ix) {
                auto& argLoadInfo = argInfos[ix];
                auto realArgType = argLoadInfo.GetLoadTimeRealType(func);
                if (ix < static_cast<int>(p->Params.size())) {
                    auto& paramInfo = p->Params[ix];
                    if (paramInfo.IsRef) {
                        if (paramInfo.Type != realArgType.Type && paramInfo.ObjectTypeId != realArgType.ObjectTypeId) {
                            std::stringstream ss;
                            ss << "api " << apiName << " arg " << ix << " dismatch error, line " << data.GetLine();
                            LogError(ss.str());
                        }
                    }
                    else {
                        if (!CanAssign(paramInfo.Type, paramInfo.ObjectTypeId, realArgType.Type, realArgType.ObjectTypeId)) {
                            std::stringstream ss;
                            ss << "api " << apiName << " arg " << ix << " dismatch error, line " << data.GetLine();
                            LogError(ss.str());
                        }
                    }
                }
            }
            if (p->RetValue.Type != BRACE_DATA_TYPE_UNKNOWN) {
                resultInfo.Type = p->RetValue.Type;
                resultInfo.ObjectTypeId = p->RetValue.ObjectTypeId;
                resultInfo.Name = GenTempVarName();
                resultInfo.VarIndex = AllocVariable(resultInfo.Name, resultInfo.Type, resultInfo.ObjectTypeId);
            }
            else {
                resultInfo = OperandLoadtimeInfo();
            }
            return true;
        }
        else {
            std::stringstream ss;
            ss << "can't find api type info, you must override TypeInference to check type info, line " << data.GetLine();
            LogError(ss.str());
            resultInfo = OperandLoadtimeInfo();
            return false;
        }
    }
    void SimpleBraceApiBase::Execute([[maybe_unused]] BraceRuntime& runtime, VariableInfo& gvars, VariableInfo& lvars, const std::vector<OperandRuntimeInfo>& argInfos, const OperandRuntimeInfo& resultInfo)const
    {
        Execute(gvars, lvars, argInfos, resultInfo);
    }
    int SimpleBraceApiBase::ExecuteImpl(BraceRuntime& runtime, VariableInfo& gvars, VariableInfo& lvars)const
    {
        for (auto&& op : m_Args) {
            if (!op.isNull()) {
                op(runtime, gvars, lvars);
                if (runtime.HasScriptError())
                    return Brace::BRACE_FLOW_CONTROL_EXCEPTION;
            }
        }
        Execute(runtime, gvars, lvars, m_ArgInfos, m_ResultInfo);
        return runtime.HasScriptError() ? Brace::BRACE_FLOW_CONTROL_EXCEPTION : Brace::BRACE_FLOW_CONTROL_NORMAL;
    }

    class GlobalVarDecl final : public AbstractBraceApi
    {
    public:
        GlobalVarDecl(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter)
        {
        }
    protected:
        virtual bool LoadFunction([[maybe_unused]] const FuncInfo& curFunc, const DslData::FunctionData& data, [[maybe_unused]] OperandLoadtimeInfo& resultInfo, [[maybe_unused]] BraceApiExecutor& executor) override
        {
            //@var : type; or @var : objType<: type params :>;
            DslData::ISyntaxComponent* param1 = data.GetParam(0);
            DslData::ISyntaxComponent* param2 = data.GetParam(1);
            if (!param1 || !param2)
                return false;
            const std::string& varId = param1->GetId();
            int varType = BRACE_DATA_TYPE_UNKNOWN;
            int objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
            const std::string& typeName = param2->GetId();
            varType = GetDataType(typeName);
            if (varType == BRACE_DATA_TYPE_OBJECT)
                objTypeId = GetObjectTypeId(*param2);

            auto* varInfo = GetGlobalVarInfo(varId);
            if (nullptr != varInfo) {
                //type check
                std::stringstream ss;
                ss << "local var redefine " << varId << " line " << data.GetLine();
                LogError(ss.str());
                return false;
            }
            else {
                //decl var
                if (varType == BRACE_DATA_TYPE_UNKNOWN) {
                    std::stringstream ss;
                    ss << "unknown type " << typeName << " line " << data.GetLine();
                    LogError(ss.str());
                    return false;
                }
            }
            AllocGlobalVariable(varId, varType, objTypeId);
            return true;
        }
    };
    class LocalVarDecl final : public AbstractBraceApi
    {
    public:
        LocalVarDecl(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter)
        {
        }
    protected:
        virtual bool LoadFunction([[maybe_unused]] const FuncInfo& curFunc, const DslData::FunctionData& data, [[maybe_unused]] OperandLoadtimeInfo& resultInfo, [[maybe_unused]] BraceApiExecutor& executor) override
        {
            //$var : type; or $var : objType<: type params :>;
            DslData::ISyntaxComponent* param1 = data.GetParam(0);
            DslData::ISyntaxComponent* param2 = data.GetParam(1);
            if (!param1 || !param2)
                return false;
            const std::string& varId = param1->GetId();
            int varType = BRACE_DATA_TYPE_UNKNOWN;
            int objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
            const std::string& typeName = param2->GetId();
            varType = GetDataType(typeName);
            if (varType == BRACE_DATA_TYPE_OBJECT)
                objTypeId = GetObjectTypeId(*param2);

            auto* varInfo = GetVarInfo(varId);
            if (nullptr != varInfo) {
                //type check
                std::stringstream ss;
                ss << "local var redefine " << varId << " line " << data.GetLine();
                LogError(ss.str());
                return false;
            }
            else {
                //decl var
                if (varType == BRACE_DATA_TYPE_UNKNOWN) {
                    std::stringstream ss;
                    ss << "unknown type " << typeName << " line " << data.GetLine();
                    LogError(ss.str());
                    return false;
                }
            }
            AllocVariable(varId, varType, objTypeId);
            return true;
        }
    };
    class GlobalVarSet final : public AbstractBraceApi
    {
    public:
        GlobalVarSet(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter), m_Exp(), m_Fptr(nullptr), m_VarIndex(INVALID_INDEX), m_SrcVarIndex(INVALID_INDEX)
        {
        }
    protected:
        virtual bool LoadFunction([[maybe_unused]] const FuncInfo& curFunc, const DslData::FunctionData& data, [[maybe_unused]] OperandLoadtimeInfo& resultInfo, [[maybe_unused]] BraceApiExecutor& executor) override
        {
            //@var = exp; or @var : type = exp;
            DslData::ISyntaxComponent* param1 = data.GetParam(0);
            DslData::ISyntaxComponent* param2 = data.GetParam(1);
            if (!param1 || !param2)
                return false;
            int varType = BRACE_DATA_TYPE_UNKNOWN;
            int objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
            DslData::FunctionData* pFunc = nullptr;
            if (param1->GetSyntaxType() == DslData::ISyntaxComponent::TYPE_FUNCTION) {
                pFunc = static_cast<DslData::FunctionData*>(param1);
                const std::string& typeName = pFunc->GetParamId(1);
                varType = GetDataType(typeName);
                if (varType == BRACE_DATA_TYPE_OBJECT)
                    objTypeId = GetObjectTypeId(*pFunc->GetParam(1));
            }
            const std::string& varId = nullptr != pFunc ? pFunc->GetParamId(0) : param1->GetId();

            OperandLoadtimeInfo argLoadInfo;
            argLoadInfo.Type = varType;
            argLoadInfo.ObjectTypeId = objTypeId;
            argLoadInfo.IsGlobal = true;
            argLoadInfo.IsTempVar = false;
            argLoadInfo.Name = varId;
            auto* varInfo = GetGlobalVarInfo(varId);
            if (nullptr != varInfo) {
                argLoadInfo.Type = varInfo->Type;
                argLoadInfo.ObjectTypeId = varInfo->ObjectTypeId;
                argLoadInfo.VarIndex = varInfo->VarIndex;
            }
            m_Exp = LoadHelper(*param2, argLoadInfo);
            //find again
            varInfo = GetGlobalVarInfo(varId);

            auto realArgType = argLoadInfo.GetLoadTimeRealType(curFunc);
            m_SrcVarIndex = argLoadInfo.VarIndex;
            bool srcIsRef = argLoadInfo.Type == BRACE_DATA_TYPE_REF;

            if (nullptr != varInfo) {
                varType = varInfo->Type;
                objTypeId = varInfo->ObjectTypeId;
                m_VarIndex = varInfo->VarIndex;
                //type check
                if (!CanAssign(varInfo->Type, varInfo->ObjectTypeId, realArgType.Type, realArgType.ObjectTypeId)) {
                    std::stringstream ss;
                    ss << "Can't assign " << GetTypeName(argLoadInfo.Type) << " to " << GetTypeName(varInfo->Type) << " line " << data.GetLine();
                    LogError(ss.str());
                    return false;
                }
            }
            else {
                //decl var
                if (varType == BRACE_DATA_TYPE_UNKNOWN) {
                    varType = realArgType.Type;
                    objTypeId = realArgType.ObjectTypeId;
                }
                //type check
                if (!CanAssign(varType, objTypeId, realArgType.Type, realArgType.ObjectTypeId)) {
                    std::stringstream ss;
                    ss << "Can't assign " << GetTypeName(argLoadInfo.Type) << " to " << GetTypeName(varType) << " line " << data.GetLine();
                    LogError(ss.str());
                    return false;
                }
                m_VarIndex = AllocGlobalVariable(varId, varType, objTypeId);
            }
            //we pass varInfo to the operand, if operand saves the result to var, no assignment is required
            if (!argLoadInfo.IsGlobal || argLoadInfo.VarIndex != m_VarIndex || argLoadInfo.Type != varType || argLoadInfo.ObjectTypeId != objTypeId) {
                m_Fptr = GetVarAssignPtr(varType, false, realArgType.Type, srcIsRef);
                if (argLoadInfo.IsGlobal)
                    executor.attach(this, &GlobalVarSet::ExecuteFromGlobal);
                else
                    executor.attach(this, &GlobalVarSet::ExecuteFromLocal);
            }
            else {
                std::swap(executor, m_Exp);
            }
            return true;
        }
    private:
        int ExecuteFromGlobal(Brace::BraceRuntime& runtime, Brace::VariableInfo& gvars, Brace::VariableInfo& lvars) const
        {
            if (!m_Exp.isNull())
                m_Exp(runtime, gvars, lvars);
            if (m_Fptr) {
                (*m_Fptr)(gvars, m_VarIndex, gvars, m_SrcVarIndex);
            }
            return 0;
        }
        int ExecuteFromLocal(Brace::BraceRuntime& runtime, Brace::VariableInfo& gvars, Brace::VariableInfo& lvars) const
        {
            if (!m_Exp.isNull())
                m_Exp(runtime, gvars, lvars);
            if (m_Fptr) {
                (*m_Fptr)(gvars, m_VarIndex, lvars, m_SrcVarIndex);
            }
            return 0;
        }
    private:
        BraceApiExecutor m_Exp;
        VarAssignPtr m_Fptr;
        int m_VarIndex;
        int m_SrcVarIndex;
    };
    class GlobalVarGet final : public AbstractBraceApi
    {
    public:
        GlobalVarGet(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter)
        {
        }
    protected:
        virtual bool LoadValue([[maybe_unused]] const FuncInfo& curFunc, const DslData::ValueData& data, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            const std::string& varId = data.GetId();
            auto* info = GetGlobalVarInfo(varId);
            if (nullptr != info) {
                resultInfo.Type = info->Type;
                resultInfo.ObjectTypeId = info->ObjectTypeId;
                resultInfo.VarIndex = info->VarIndex;
                resultInfo.IsGlobal = true;
                resultInfo.IsTempVar = false;
                resultInfo.Name = varId;
            }
            else {
                std::stringstream ss;
                ss << "undefined global var " << data.GetId() << " line " << data.GetLine();
                LogError(ss.str());
                return false;
            }
            executor = nullptr;
            return true;
        }
    };
    class LocalVarSet final : public AbstractBraceApi
    {
    public:
        LocalVarSet(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter), m_Exp(), m_Fptr(nullptr), m_VarIndex(INVALID_INDEX), m_SrcVarIndex(INVALID_INDEX)
        {
        }
    protected:
        virtual bool LoadFunction([[maybe_unused]] const FuncInfo& curFunc, const DslData::FunctionData& data, [[maybe_unused]] OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            //$var = exp; or $var : type = exp;
            DslData::ISyntaxComponent* param1 = data.GetParam(0);
            DslData::ISyntaxComponent* param2 = data.GetParam(1);
            if (!param1 || !param2)
                return false;
            int varType = BRACE_DATA_TYPE_UNKNOWN;
            int objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
            bool addNew = false;
            DslData::FunctionData* pFunc = nullptr;
            if (param1->GetSyntaxType() == DslData::ISyntaxComponent::TYPE_FUNCTION) {
                addNew = true;
                pFunc = static_cast<DslData::FunctionData*>(param1);
                const std::string& typeName = pFunc->GetParamId(1);
                varType = GetDataType(typeName);
                if (varType == BRACE_DATA_TYPE_OBJECT)
                    objTypeId = GetObjectTypeId(*pFunc->GetParam(1));
            }
            const std::string& varId = nullptr != pFunc ? pFunc->GetParamId(0) : param1->GetId();

            OperandLoadtimeInfo argLoadInfo;
            argLoadInfo.Type = varType;
            argLoadInfo.ObjectTypeId = objTypeId;
            argLoadInfo.IsGlobal = false;
            argLoadInfo.IsTempVar = false;
            argLoadInfo.Name = varId;
            auto* varInfo = GetVarInfo(varId);
            if (nullptr != varInfo) {
                argLoadInfo.Type = varInfo->Type;
                argLoadInfo.ObjectTypeId = varInfo->ObjectTypeId;
                argLoadInfo.VarIndex = varInfo->VarIndex;
            }
            m_Exp = LoadHelper(*param2, argLoadInfo);
            //find again
            varInfo = GetVarInfo(varId);

            auto realArgType = argLoadInfo.GetLoadTimeRealType(curFunc);
            m_SrcVarIndex = argLoadInfo.VarIndex;
            bool srcIsRef = argLoadInfo.Type == BRACE_DATA_TYPE_REF;

            bool isRef = false;
            if (nullptr != varInfo) {
                if (addNew) {
                    std::stringstream ss;
                    ss << "duplicated var define " << varId << " type " << GetTypeName(varInfo->Type) << " line " << data.GetLine();
                    LogError(ss.str());
                    return false;
                }
                else {
                    varType = varInfo->Type;
                    m_VarIndex = varInfo->VarIndex;
                    DataTypeInfo realVarType(varType, varInfo->ObjectTypeId);
                    if (varType == BRACE_DATA_TYPE_REF) {
                        auto& ri = curFunc.VarInitInfo.ReferenceVars[m_VarIndex];
                        realVarType = DataTypeInfo(ri.Type, ri.ObjectTypeId);
                        isRef = true;
                        varType = realVarType.Type;
                        objTypeId = realVarType.ObjectTypeId;
                    }
                    //type check
                    if (!CanAssign(realVarType.Type, realVarType.ObjectTypeId, realArgType.Type, realArgType.ObjectTypeId)) {
                        std::stringstream ss;
                        ss << "Can't assign " << GetTypeName(argLoadInfo.Type) << " to " << GetTypeName(varInfo->Type) << " line " << data.GetLine();
                        LogError(ss.str());
                        return false;
                    }
                }
            }
            else {
                //decl var
                if (varType == BRACE_DATA_TYPE_UNKNOWN) {
                    varType = realArgType.Type;
                    objTypeId = realArgType.ObjectTypeId;
                }
                //type check
                if (!CanAssign(varType, objTypeId, realArgType.Type, realArgType.ObjectTypeId)) {
                    std::stringstream ss;
                    ss << "Can't assign " << GetTypeName(argLoadInfo.Type) << " to " << GetTypeName(varType) << " line " << data.GetLine();
                    LogError(ss.str());
                    return false;
                }
                m_VarIndex = AllocVariable(varId, varType, objTypeId);
            }
            //we pass varInfo to the operand, if operand saves the result to var, no assignment is required
            if (argLoadInfo.IsGlobal || argLoadInfo.VarIndex != m_VarIndex || argLoadInfo.Type != varType || argLoadInfo.ObjectTypeId != objTypeId) {
                m_Fptr = GetVarAssignPtr(varType, isRef, realArgType.Type, srcIsRef);
                if (argLoadInfo.IsGlobal)
                    executor.attach(this, &LocalVarSet::ExecuteFromGlobal);
                else
                    executor.attach(this, &LocalVarSet::ExecuteFromLocal);
            }
            else {
                std::swap(executor, m_Exp);
            }
            return true;
        }
    private:
        int ExecuteFromGlobal(Brace::BraceRuntime& runtime, Brace::VariableInfo& gvars, Brace::VariableInfo& lvars) const
        {
            if (!m_Exp.isNull())
                m_Exp(runtime, gvars, lvars);
            if (m_Fptr) {
                (*m_Fptr)(lvars, m_VarIndex, gvars, m_SrcVarIndex);
            }
            return 0;
        }
        int ExecuteFromLocal(Brace::BraceRuntime& runtime, Brace::VariableInfo& gvars, Brace::VariableInfo& lvars) const
        {
            if (!m_Exp.isNull())
                m_Exp(runtime, gvars, lvars);
            if (m_Fptr) {
                (*m_Fptr)(lvars, m_VarIndex, lvars, m_SrcVarIndex);
            }
            return 0;
        }
    private:
        BraceApiExecutor m_Exp;
        VarAssignPtr m_Fptr;
        int m_VarIndex;
        int m_SrcVarIndex;
    };
    class LocalVarGet final : public AbstractBraceApi
    {
    public:
        LocalVarGet(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter)
        {
        }
    protected:
        virtual bool LoadValue([[maybe_unused]] const FuncInfo& curFunc, const DslData::ValueData& data, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            const std::string& varId = data.GetId();
            auto* info = GetVarInfo(varId);
            if (nullptr != info) {
                resultInfo.Type = info->Type;
                resultInfo.ObjectTypeId = info->ObjectTypeId;
                resultInfo.VarIndex = info->VarIndex;
                resultInfo.IsGlobal = false;
                resultInfo.IsTempVar = false;
                resultInfo.Name = varId;
            }
            else {
                std::stringstream ss;
                ss << "undefined local var " << data.GetId() << " line " << data.GetLine();
                LogError(ss.str());
                return false;
            }
            executor = nullptr;
            return true;
        }
    };
    class ConstGet final : public AbstractBraceApi
    {
    public:
        ConstGet(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter)
        {
        }
    protected:
        virtual bool LoadValue([[maybe_unused]] const FuncInfo& curFunc, const DslData::ValueData& data, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            const std::string& varId = data.GetId();
            auto* info = GetConstInfo(data.GetIdType(), varId);
            if (nullptr != info) {
                resultInfo.Type = info->Type;
                resultInfo.ObjectTypeId = info->ObjectTypeId;
                resultInfo.VarIndex = info->VarIndex;
                resultInfo.IsGlobal = true;
                resultInfo.IsTempVar = false;
                resultInfo.IsConst = true;
                resultInfo.Name = varId;
            }
            else {
                resultInfo.VarIndex = AllocConst(data.GetIdType(), varId, resultInfo.Type, resultInfo.ObjectTypeId);
                resultInfo.IsGlobal = true;
                resultInfo.IsTempVar = false;
                resultInfo.IsConst = true;
                resultInfo.Name = varId;
            }
            executor = nullptr;
            return true;
        }
    };
    class BreakExp final : public AbstractBraceApi
    {
    public:
        BreakExp(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter)
        {
        }
    protected:
        virtual bool LoadValue([[maybe_unused]] const FuncInfo& curFunc, [[maybe_unused]] const DslData::ValueData& data, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            resultInfo = OperandLoadtimeInfo();
            executor.attach(this, &BreakExp::Execute);
            return false;
        }
    private:
        int Execute([[maybe_unused]] Brace::BraceRuntime& runtime, [[maybe_unused]] Brace::VariableInfo& gvars, [[maybe_unused]] Brace::VariableInfo& lvars)const
        {
            return BRACE_FLOW_CONTROL_BREAK;
        }
    };
    class ContinueExp final : public AbstractBraceApi
    {
    public:
        ContinueExp(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter)
        {
        }
    protected:
        virtual bool LoadValue([[maybe_unused]] const FuncInfo& curFunc, [[maybe_unused]] const DslData::ValueData& data, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            resultInfo = OperandLoadtimeInfo();
            executor.attach(this, &ContinueExp::Execute);
            return false;
        }
    private:
        int Execute([[maybe_unused]] Brace::BraceRuntime& runtime, [[maybe_unused]] Brace::VariableInfo& gvars, [[maybe_unused]] Brace::VariableInfo& lvars)const
        {
            return BRACE_FLOW_CONTROL_CONTINUE;
        }
    };
    class ReturnExp final : public AbstractBraceApi
    {
    public:
        ReturnExp(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter), m_Arg(), m_ArgInfo(), m_ResultInfo(), m_Assign(nullptr)
        {
        }
    protected:
        virtual bool LoadFunction(const FuncInfo& curFunc, const DslData::FunctionData& data, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            //return(...); or return <- expression;
            resultInfo.Type = curFunc.RetValue.Type;
            resultInfo.ObjectTypeId = curFunc.RetValue.ObjectTypeId;
            resultInfo.VarIndex = curFunc.RetValue.VarIndex;
            if (!data.IsHighOrder()) {
                OperandLoadtimeInfo loadInfo;
                if (data.IsOperatorParamClass() && data.GetParamNum() == 2) {
                    auto* exp = data.GetParam(1);
                    m_Arg = LoadHelper(*exp, loadInfo);
                }
                else {
                    auto* exp = data.GetParam(0);
                    m_Arg = LoadHelper(*exp, loadInfo);
                }
                m_Assign = GetVarAssignPtr(resultInfo.Type, false, loadInfo.Type, loadInfo.GetLoadTimeRealType(curFunc).Type == BRACE_DATA_TYPE_REF);
                m_ArgInfo = loadInfo;
                m_ResultInfo = resultInfo;
                if (loadInfo.IsGlobal)
                    executor.attach(this, &ReturnExp::ExecuteG);
                else
                    executor.attach(this, &ReturnExp::ExecuteL);
                return true;
            }
            std::stringstream ss;
            ss << "return syntax error, line " << data.GetLine();
            LogError(ss.str());
            return false;
        }
        virtual bool LoadStatement(const FuncInfo& curFunc, const DslData::StatementData& data, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            //return symbol;
            resultInfo.Type = curFunc.RetValue.Type;
            resultInfo.ObjectTypeId = curFunc.RetValue.ObjectTypeId;
            resultInfo.VarIndex = curFunc.RetValue.VarIndex;
            if (data.GetFunctionNum() == 2) {
                auto* f1 = data.GetFirst()->AsValue();
                auto* f2 = data.GetSecond()->AsValue();
                if (f1 && f2) {
                    OperandLoadtimeInfo loadInfo;
                    m_Arg = LoadHelper(*f2, loadInfo);
                    m_Assign = GetVarAssignPtr(resultInfo.Type, false, loadInfo.GetLoadTimeRealType(curFunc).Type, loadInfo.Type == BRACE_DATA_TYPE_REF);
                    m_ArgInfo = loadInfo;
                    m_ResultInfo = resultInfo;
                    if (loadInfo.IsGlobal)
                        executor.attach(this, &ReturnExp::ExecuteG);
                    else
                        executor.attach(this, &ReturnExp::ExecuteL);
                    return true;
                }
            }
            std::stringstream ss;
            ss << "return syntax error, line " << data.GetLine();
            LogError(ss.str());
            return false;
        }
    private:
        int ExecuteG(Brace::BraceRuntime& runtime, Brace::VariableInfo& gvars, Brace::VariableInfo& lvars) const
        {
            if (!m_Arg.isNull())
                m_Arg(runtime, gvars, lvars);
            if (m_Assign) {
                (*m_Assign)(lvars, m_ResultInfo.VarIndex, gvars, m_ArgInfo.VarIndex);
            }
            return BRACE_FLOW_CONTROL_RETURN;
        }
        int ExecuteL(Brace::BraceRuntime& runtime, Brace::VariableInfo& gvars, Brace::VariableInfo& lvars) const
        {
            if (!m_Arg.isNull())
                m_Arg(runtime, gvars, lvars);
            if (m_Assign) {
                (*m_Assign)(lvars, m_ResultInfo.VarIndex, lvars, m_ArgInfo.VarIndex);
            }
            return BRACE_FLOW_CONTROL_RETURN;
        }
    private:
        BraceApiExecutor m_Arg;
        OperandRuntimeInfo m_ArgInfo;
        OperandRuntimeInfo m_ResultInfo;
        VarAssignPtr m_Assign;
    };
    class ThrowExp final : public SimpleBraceApiBase
    {
    public:
        ThrowExp(BraceCodeStructure& interpreter) :SimpleBraceApiBase(interpreter)
        {
        }
    protected:
        virtual bool TypeInference([[maybe_unused]] const FuncInfo& func, const DslData::FunctionData& data, const std::vector<OperandLoadtimeInfo>& argInfos, OperandLoadtimeInfo& resultInfo) override
        {
            resultInfo = OperandLoadtimeInfo();
            if (argInfos.size() > 1 || (!argInfos.empty() && argInfos[0].Type != BRACE_DATA_TYPE_STRING)) {
                std::stringstream ss;
                ss << "throw syntax error, expected throw([message:string]), line " << data.GetLine();
                LogError(ss.str());
                return false;
            }
            return true;
        }
        virtual void Execute([[maybe_unused]] VariableInfo& gvars, [[maybe_unused]] VariableInfo& lvars, [[maybe_unused]] const std::vector<OperandRuntimeInfo>& argInfos, [[maybe_unused]] const OperandRuntimeInfo& resultInfo)const override
        {
        }
        virtual void Execute(BraceRuntime& runtime, VariableInfo& gvars, VariableInfo& lvars, const std::vector<OperandRuntimeInfo>& argInfos, [[maybe_unused]] const OperandRuntimeInfo& resultInfo)const override
        {
            if (argInfos.empty()) {
                if (runtime.HasCurrentScriptError())
                    runtime.SetScriptError(runtime.GetCurrentScriptError());
                else
                    runtime.SetScriptError("no current script error");
            }
            else {
                const auto& info = argInfos[0];
                runtime.SetScriptError(VarGetString(info.IsGlobal ? gvars : lvars, info.VarIndex));
            }
        }
    };
    class FunctionDefine final : public AbstractBraceApi
    {
    public:
        FunctionDefine(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter)
        {
        }
    protected:
        virtual bool LoadFunction([[maybe_unused]] const FuncInfo& funcInfo, const DslData::FunctionData& data, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            //func(name){...};
            if (data.IsHighOrder()) {
                const std::string& func = data.GetLowerOrderFunction().GetParamId(0);
                auto* curFunc = PushFuncInfo(func);
                int num = data.GetParamNum();
                for (int ix = 0; ix < num; ++ix) {
                    auto* exp = data.GetParam(ix);
                    OperandLoadtimeInfo expLoadInfo;
                    auto statement = LoadHelper(*exp, expLoadInfo);
                    if (!statement.isNull())
                        curFunc->Codes.push_back(std::move(statement));
                }
                resultInfo = OperandLoadtimeInfo();
                executor = nullptr;
                PopFuncInfo();
                return true;
            }
            else {
                std::stringstream ss;
                ss << "func syntax error " << data.GetParamId(0) << " line " << data.GetLine();
                LogError(ss.str());
            }
            return false;
        }
        virtual bool LoadStatement([[maybe_unused]] const FuncInfo& funcInfo, const DslData::StatementData& data, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            //func(name)params($a:int32,$b:int8,...)int{...}; or func(name)params($a:int32,$b:int8,...){...};
            bool hasError = false;
            if (data.GetFunctionNum() == 2) {
                auto* f1 = data.GetFirst()->AsFunction();
                auto* f2 = data.GetSecond()->AsFunction();
                if (f1 && !f1->IsHighOrder() && f1->HaveParam() && f2 && f2->IsHighOrder() && f2->HaveStatement()) {
                    const std::string& func = f1->GetParamId(0);
                    auto* newFunc = PushFuncInfo(func);
                    auto& callData = f2->GetLowerOrderFunction();
                    for (int ix = 0; ix < callData.GetParamNum(); ++ix) {
                        auto* p = callData.GetParam(ix);
                        if (p->GetSyntaxType() == DslData::ISyntaxComponent::TYPE_FUNCTION) {
                            auto* pf = static_cast<const DslData::FunctionData*>(p);
                            if (pf->IsOperatorParamClass() && pf->GetId() == ":") {
                                auto& name = pf->GetParamId(0);
                                auto* typeParam = pf->GetParam(1);
                                auto pti = ParseParamTypeInfo(*typeParam);
                                if (pti.IsRef) {
                                    int varIndex = AllocVariable(name, BRACE_DATA_TYPE_REF, PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ);
                                    newFunc->VarInitInfo.ReferenceVars[varIndex] = ReferenceInfo(pti.Type, pti.ObjectTypeId, INVALID_INDEX, nullptr);
                                    newFunc->Params.push_back(ParamRetInfo(name, pti.Type, pti.ObjectTypeId, varIndex, true));
                                }
                                else{
                                    int varIndex = AllocVariable(name, pti.Type, pti.ObjectTypeId);
                                    newFunc->Params.push_back(ParamRetInfo(name, pti.Type, pti.ObjectTypeId, varIndex, false));
                                }
                            }
                        }
                        else {
                            hasError = true;
                        }
                    }
                    int num = f2->GetParamNum();
                    for (int ix = 0; ix < num; ++ix) {
                        auto* exp = f2->GetParam(ix);
                        OperandLoadtimeInfo expLoadInfo;
                        auto statement = LoadHelper(*exp, expLoadInfo);
                        if (!statement.isNull())
                            newFunc->Codes.push_back(std::move(statement));
                    }
                    resultInfo = OperandLoadtimeInfo();
                    executor = nullptr;
                    PopFuncInfo();
                    return true;
                }
                else {
                    hasError = true;
                }
            }
            else if (data.GetFunctionNum() == 3) {
                auto* f1 = data.GetFirst()->AsFunction();
                auto* f2 = data.GetSecond()->AsFunction();
                auto* f3 = data.GetThird()->AsFunction();
                if (f1 && !f1->IsHighOrder() && f1->HaveParam() &&
                    f2 && !f2->IsHighOrder() && f2->HaveParam() &&
                    f3 && f3->HaveStatement()) {
                    const std::string& func = f1->GetParamId(0);
                    auto* newFunc = PushFuncInfo(func);
                    auto& callData = *f2;
                    for (int ix = 0; ix < callData.GetParamNum(); ++ix) {
                        auto* p = callData.GetParam(ix);
                        if (p->GetSyntaxType() == DslData::ISyntaxComponent::TYPE_FUNCTION) {
                            auto* pf = static_cast<const DslData::FunctionData*>(p);
                            if (pf->IsOperatorParamClass() && pf->GetId() == ":") {
                                auto& name = pf->GetParamId(0);
                                auto* typeParam = pf->GetParam(1);
                                auto pti = ParseParamTypeInfo(*typeParam);
                                if (pti.IsRef) {
                                    int varIndex = AllocVariable(name, BRACE_DATA_TYPE_REF, PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ);
                                    newFunc->VarInitInfo.ReferenceVars[varIndex] = ReferenceInfo(pti.Type, pti.ObjectTypeId, INVALID_INDEX, nullptr);
                                    newFunc->Params.push_back(ParamRetInfo(name, pti.Type, pti.ObjectTypeId, varIndex, true));
                                }
                                else {
                                    int varIndex = AllocVariable(name, pti.Type, pti.ObjectTypeId);
                                    newFunc->Params.push_back(ParamRetInfo(name, pti.Type, pti.ObjectTypeId, varIndex, false));
                                }
                            }
                        }
                        else {
                            hasError = true;
                        }
                    }
                    if (f3->IsHighOrder() && f3->GetLowerOrderFunction().GetParamClassUnmasked() == DslData::FunctionData::PARAM_CLASS_ANGLE_BRACKET_COLON) {
                        auto& typeName = f3->GetId();
                        int type = GetDataType(typeName);
                        int objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                        if (type == BRACE_DATA_TYPE_OBJECT) {
                            objTypeId = GetObjectTypeId(f3->GetLowerOrderFunction());
                        }
                        std::string tname = GenTempVarName();
                        int varIndex = AllocVariable(tname, type, objTypeId);
                        newFunc->RetValue = ParamRetInfo(tname, type, objTypeId, varIndex);
                    }
                    else if (!f3->IsHighOrder()) {
                        auto& typeName = f3->GetId();
                        int type = GetDataType(typeName);
                        int objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                        if (type == BRACE_DATA_TYPE_OBJECT) {
                            objTypeId = GetObjectTypeId(f3->GetName());
                        }
                        std::string tname = GenTempVarName();
                        int varIndex = AllocVariable(tname, type, objTypeId);
                        newFunc->RetValue = ParamRetInfo(tname, type, objTypeId, varIndex);
                    }
                    else {
                        hasError = true;
                    }
                    int num = f3->GetParamNum();
                    for (int ix = 0; ix < num; ++ix) {
                        auto* exp = f3->GetParam(ix);
                        OperandLoadtimeInfo expLoadInfo;
                        auto statement = LoadHelper(*exp, expLoadInfo);
                        if (!statement.isNull())
                            newFunc->Codes.push_back(std::move(statement));
                    }
                    resultInfo = OperandLoadtimeInfo();
                    executor = nullptr;
                    PopFuncInfo();
                    if (!hasError) {
                        return true;
                    }
                }
                else {
                    hasError = true;
                }
            }
            if (hasError) {
                auto* f = data.GetFirst()->AsFunction();
                std::stringstream ss;
                ss << "func syntax error " << (f ? f->GetParamId(0) : std::string("noname")) << " line " << data.GetLine();
                LogError(ss.str());
            }
            return false;
        }
    };
    UnaryOperatorBaseExp::UnaryOperatorBaseExp(BraceCodeStructure& interpreter, bool isAssignment) :AbstractBraceApi(interpreter), m_IsAssignment(isAssignment), m_Op1(), m_ArgInfo1(), m_ResultInfo()
    {
    }
    bool UnaryOperatorBaseExp::LoadCall(const FuncInfo& curFunc, const DslData::FunctionData& data, std::vector<OperandLoadtimeInfo>& argLoadInfos, std::vector<BraceApiExecutor>& args, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor)
    {
        bool isAssignment = m_IsAssignment;
        auto& argInfo1 = argLoadInfos[0];
        if (!resultInfo.IsTempVar && !m_IsAssignment) {
            m_IsAssignment = true;
        }
        int resultType = BRACE_DATA_TYPE_UNKNOWN;
        bool r = BuildExecutor(data, IsReferenceType(argInfo1.Type), argInfo1.GetLoadTimeRealType(curFunc), resultType, executor);
        if (isAssignment) {
            resultInfo = argInfo1;
        }
        else if (m_IsAssignment) {
            if ((resultInfo.Type == resultType || resultInfo.Type == BRACE_DATA_TYPE_UNKNOWN) && resultInfo.ObjectTypeId == PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ){
                //result and var type match, no temp var needed.
                if (resultInfo.VarIndex == INVALID_INDEX) {
                    resultInfo.Type = resultType;
                    resultInfo.ObjectTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                    if (resultInfo.IsGlobal)
                        resultInfo.VarIndex = AllocGlobalVariable(resultInfo.Name, resultInfo.Type, resultInfo.ObjectTypeId);
                    else
                        resultInfo.VarIndex = AllocVariable(resultInfo.Name, resultInfo.Type, resultInfo.ObjectTypeId);
                }
            }
            else {
                resultInfo.Type = resultType;
                resultInfo.ObjectTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                resultInfo.Name = GenTempVarName();
                if (resultInfo.IsGlobal)
                    resultInfo.VarIndex = AllocGlobalVariable(resultInfo.Name, resultInfo.Type, resultInfo.ObjectTypeId);
                else
                    resultInfo.VarIndex = AllocVariable(resultInfo.Name, resultInfo.Type, resultInfo.ObjectTypeId);
            }
        }
        else {
            resultInfo.Type = resultType;
            resultInfo.ObjectTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
            resultInfo.Name = GenTempVarName();
            resultInfo.VarIndex = AllocVariable(resultInfo.Name, resultInfo.Type, resultInfo.ObjectTypeId);
        }
        m_Op1 = args[0];
        m_ArgInfo1 = argInfo1;
        m_ResultInfo = resultInfo;
        return r;
    }
    BinaryOperatorBaseExp::BinaryOperatorBaseExp(BraceCodeStructure& interpreter, bool isAssignment) :AbstractBraceApi(interpreter), m_IsAssignment(isAssignment), m_Op1(), m_Op2(), m_ArgInfo1(), m_ArgInfo2(), m_ResultInfo()
    {
    }
    bool BinaryOperatorBaseExp::LoadCall(const FuncInfo& curFunc, const DslData::FunctionData& data, std::vector<OperandLoadtimeInfo>& argLoadInfos, std::vector<BraceApiExecutor>& args, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor)
    {
        bool isAssignment = m_IsAssignment;
        auto& argInfo1 = argLoadInfos[0];
        auto& argInfo2 = argLoadInfos[1];
        if (!resultInfo.IsTempVar && !m_IsAssignment) {
            m_IsAssignment = true;
        }
        int resultType = BRACE_DATA_TYPE_UNKNOWN;
        bool r = BuildExecutor(data, IsReferenceType(argInfo1.Type), IsReferenceType(argInfo2.Type), argInfo1.GetLoadTimeRealType(curFunc), argInfo2.GetLoadTimeRealType(curFunc), resultType, executor);
        if (isAssignment) {
            resultInfo = argInfo1;
        }
        else if (m_IsAssignment) {
            if ((resultInfo.Type == resultType || resultInfo.Type == BRACE_DATA_TYPE_UNKNOWN) && resultInfo.ObjectTypeId == PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ) {
                //result and var type match, no temp var needed.
                if (resultInfo.VarIndex == INVALID_INDEX) {
                    resultInfo.Type = resultType;
                        resultInfo.ObjectTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                        if (resultInfo.IsGlobal)
                            resultInfo.VarIndex = AllocGlobalVariable(resultInfo.Name, resultInfo.Type, resultInfo.ObjectTypeId);
                        else
                            resultInfo.VarIndex = AllocVariable(resultInfo.Name, resultInfo.Type, resultInfo.ObjectTypeId);
                }
            }
            else {
                resultInfo.Type = resultType;
                resultInfo.ObjectTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                resultInfo.Name = GenTempVarName();
                if (resultInfo.IsGlobal)
                    resultInfo.VarIndex = AllocGlobalVariable(resultInfo.Name, resultInfo.Type, resultInfo.ObjectTypeId);
                else
                    resultInfo.VarIndex = AllocVariable(resultInfo.Name, resultInfo.Type, resultInfo.ObjectTypeId);
            }
        }
        else {
            resultInfo.Type = resultType;
            resultInfo.ObjectTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
            resultInfo.Name = GenTempVarName();
            resultInfo.VarIndex = AllocVariable(resultInfo.Name, resultInfo.Type, resultInfo.ObjectTypeId);
        }
        m_Op1 = args[0];
        m_Op2 = args[1];
        m_ArgInfo1 = argInfo1;
        m_ArgInfo2 = argInfo2;
        m_ResultInfo = resultInfo;
        return r;
    }
    class CondExp final : public AbstractBraceApi
    {
    public:
        CondExp(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter), m_Op1(), m_Op2(), m_Op3(), m_ArgInfo1(), m_ArgInfo2(), m_ArgInfo3(), m_ResultInfo()
        {
        }
    protected:
        virtual bool LoadStatement(const FuncInfo& curFunc, const DslData::StatementData& data, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            auto* funcData1 = data.GetFirst()->AsFunction();
            auto* funcData2 = data.GetSecond()->AsFunction();
            if (funcData1->IsHighOrder() && funcData1->HaveLowerOrderParam() && funcData2->GetId() == ":" && funcData2->HaveParamOrStatement()) {
                auto* cond = funcData1->GetLowerOrderFunction().GetParam(0);
                auto* op1 = funcData1->GetParam(0);
                auto* op2 = funcData2->GetParam(0);
                OperandLoadtimeInfo argInfo1, argInfo2, argInfo3;
                m_Op1 = LoadHelper(*cond, argInfo1);
                m_Op2 = LoadHelper(*op1, argInfo2);
                m_Op3 = LoadHelper(*op2, argInfo3);
                m_ArgInfo1 = argInfo1;
                m_ArgInfo2 = argInfo2;
                m_ArgInfo3 = argInfo3;
                auto realType1 = argInfo1.GetLoadTimeRealType(curFunc);
                auto realType2 = argInfo2.GetLoadTimeRealType(curFunc);
                auto realType3 = argInfo3.GetLoadTimeRealType(curFunc);
                resultInfo.ObjectTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                if (realType2.Type == BRACE_DATA_TYPE_OBJECT && realType2.Type == realType3.Type && realType2.ObjectTypeId == realType3.ObjectTypeId) {
                    resultInfo.Type = realType2.Type;
                    resultInfo.ObjectTypeId = realType2.ObjectTypeId;
                }
                if (realType2.Type == BRACE_DATA_TYPE_STRING || realType3.Type == BRACE_DATA_TYPE_STRING) {
                    resultInfo.Type = BRACE_DATA_TYPE_STRING;
                    executor.attach(this, &CondExp::ExecuteString);
                }
                else if (realType2.Type == BRACE_DATA_TYPE_BOOL && realType3.Type == BRACE_DATA_TYPE_BOOL) {
                    resultInfo.Type = BRACE_DATA_TYPE_BOOL;
                    executor.attach(this, &CondExp::ExecuteBool);
                }
                else if (NeedFloatArithUnit(realType2.Type, realType3.Type)) {
                    resultInfo.Type = GetMaxType(realType2.Type, realType3.Type);
                    executor.attach(this, &CondExp::ExecuteFloat);
                }
                else if (NeedUnsignedArithUnit(realType2.Type, realType3.Type)) {
                    resultInfo.Type = GetMaxType(realType2.Type, realType3.Type);
                    executor.attach(this, &CondExp::ExecuteUInt);
                }
                else {
                    resultInfo.Type = GetMaxType(realType2.Type, realType3.Type);
                    executor.attach(this, &CondExp::ExecuteInt);
                }
                resultInfo.Name = GenTempVarName();
                resultInfo.VarIndex = AllocVariable(resultInfo.Name, resultInfo.Type, resultInfo.ObjectTypeId);
                m_ResultInfo = resultInfo;
                return true;
            }
            else {
                //error
                std::stringstream ss;
                ss << "BraceScript error, " << data.GetId() << " line " << data.GetLine();
                LogError(ss.str());
                return false;
            }
        }
    private:
        int ExecuteInt(Brace::BraceRuntime& runtime, Brace::VariableInfo& gvars, Brace::VariableInfo& lvars) const
        {
            if (!m_Op1.isNull())
                m_Op1(runtime, gvars, lvars);
            bool v = VarGetBoolean(m_ArgInfo1.IsGlobal ? gvars : lvars, m_ArgInfo1.Type, m_ArgInfo1.VarIndex);
            if (v) {
                if (!m_Op2.isNull())
                    m_Op2(runtime, gvars, lvars);
                int64_t val = VarGetI64(m_ArgInfo2.IsGlobal ? gvars : lvars, m_ArgInfo2.Type, m_ArgInfo2.VarIndex);
                VarSetI64(lvars, m_ResultInfo.Type, m_ResultInfo.VarIndex, val);
            }
            else {
                if (!m_Op3.isNull())
                    m_Op3(runtime, gvars, lvars);
                int64_t val = VarGetI64(m_ArgInfo3.IsGlobal ? gvars : lvars, m_ArgInfo3.Type, m_ArgInfo3.VarIndex);
                VarSetI64(lvars, m_ResultInfo.Type, m_ResultInfo.VarIndex, val);
            }
            return BRACE_FLOW_CONTROL_NORMAL;
        }
        int ExecuteUInt(Brace::BraceRuntime& runtime, Brace::VariableInfo& gvars, Brace::VariableInfo& lvars) const
        {
            if (!m_Op1.isNull())
                m_Op1(runtime, gvars, lvars);
            bool v = VarGetBoolean(m_ArgInfo1.IsGlobal ? gvars : lvars, m_ArgInfo1.Type, m_ArgInfo1.VarIndex);
            if (v) {
                if (!m_Op2.isNull())
                    m_Op2(runtime, gvars, lvars);
                uint64_t val = VarGetU64(m_ArgInfo2.IsGlobal ? gvars : lvars, m_ArgInfo2.Type, m_ArgInfo2.VarIndex);
                VarSetU64(lvars, m_ResultInfo.Type, m_ResultInfo.VarIndex, val);
            }
            else {
                if (!m_Op3.isNull())
                    m_Op3(runtime, gvars, lvars);
                uint64_t val = VarGetU64(m_ArgInfo3.IsGlobal ? gvars : lvars, m_ArgInfo3.Type, m_ArgInfo3.VarIndex);
                VarSetU64(lvars, m_ResultInfo.Type, m_ResultInfo.VarIndex, val);
            }
            return BRACE_FLOW_CONTROL_NORMAL;
        }
        int ExecuteFloat(Brace::BraceRuntime& runtime, Brace::VariableInfo& gvars, Brace::VariableInfo& lvars) const
        {
            if (!m_Op1.isNull())
                m_Op1(runtime, gvars, lvars);
            bool v = VarGetBoolean(m_ArgInfo1.IsGlobal ? gvars : lvars, m_ArgInfo1.Type, m_ArgInfo1.VarIndex);
            if (v) {
                if (!m_Op2.isNull())
                    m_Op2(runtime, gvars, lvars);
                double val = VarGetF64(m_ArgInfo2.IsGlobal ? gvars : lvars, m_ArgInfo2.Type, m_ArgInfo2.VarIndex);
                VarSetF64(lvars, m_ResultInfo.Type, m_ResultInfo.VarIndex, val);
            }
            else {
                if (!m_Op3.isNull())
                    m_Op3(runtime, gvars, lvars);
                double val = VarGetF64(m_ArgInfo3.IsGlobal ? gvars : lvars, m_ArgInfo3.Type, m_ArgInfo3.VarIndex);
                VarSetF64(lvars, m_ResultInfo.Type, m_ResultInfo.VarIndex, val);
            }
            return BRACE_FLOW_CONTROL_NORMAL;
        }
        int ExecuteString(Brace::BraceRuntime& runtime, Brace::VariableInfo& gvars, Brace::VariableInfo& lvars) const
        {
            if (!m_Op1.isNull())
                m_Op1(runtime, gvars, lvars);
            bool v = VarGetBoolean(m_ArgInfo1.IsGlobal ? gvars : lvars, m_ArgInfo1.Type, m_ArgInfo1.VarIndex);
            if (v) {
                if (!m_Op2.isNull())
                    m_Op2(runtime, gvars, lvars);
                std::string val = VarGetStr(m_ArgInfo2.IsGlobal ? gvars : lvars, m_ArgInfo2.Type, m_ArgInfo2.VarIndex);
                VarSetStr(lvars, m_ResultInfo.Type, m_ResultInfo.VarIndex, val);
            }
            else {
                if (!m_Op3.isNull())
                    m_Op3(runtime, gvars, lvars);
                std::string val = VarGetStr(m_ArgInfo3.IsGlobal ? gvars : lvars, m_ArgInfo3.Type, m_ArgInfo3.VarIndex);
                VarSetStr(lvars, m_ResultInfo.Type, m_ResultInfo.VarIndex, val);
            }
            return BRACE_FLOW_CONTROL_NORMAL;
        }
        int ExecuteBool(Brace::BraceRuntime& runtime, Brace::VariableInfo& gvars, Brace::VariableInfo& lvars) const
        {
            if (!m_Op1.isNull())
                m_Op1(runtime, gvars, lvars);
            bool v = VarGetBoolean(m_ArgInfo1.IsGlobal ? gvars : lvars, m_ArgInfo1.Type, m_ArgInfo1.VarIndex);
            if (v) {
                if (!m_Op2.isNull())
                    m_Op2(runtime, gvars, lvars);
                bool val = VarGetBoolean(m_ArgInfo2.IsGlobal ? gvars : lvars, m_ArgInfo2.Type, m_ArgInfo2.VarIndex);
                VarSetBoolean(lvars, m_ResultInfo.Type, m_ResultInfo.VarIndex, val);
            }
            else {
                if (!m_Op3.isNull())
                    m_Op3(runtime, gvars, lvars);
                bool val = VarGetBoolean(m_ArgInfo3.IsGlobal ? gvars : lvars, m_ArgInfo3.Type, m_ArgInfo3.VarIndex);
                VarSetBoolean(lvars, m_ResultInfo.Type, m_ResultInfo.VarIndex, val);
            }
            return BRACE_FLOW_CONTROL_NORMAL;
        }
    private:
        BraceApiExecutor m_Op1;
        BraceApiExecutor m_Op2;
        BraceApiExecutor m_Op3;
        OperandRuntimeInfo m_ArgInfo1;
        OperandRuntimeInfo m_ArgInfo2;
        OperandRuntimeInfo m_ArgInfo3;
        OperandRuntimeInfo m_ResultInfo;
    };
    class EchoExp final : public AbstractBraceApi
    {
    public:
        EchoExp(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter)
        {
        }
    protected:
        virtual bool LoadCall([[maybe_unused]] const FuncInfo& curFunc, [[maybe_unused]] const DslData::FunctionData& data, std::vector<OperandLoadtimeInfo>& argLoadInfos, std::vector<BraceApiExecutor>& args, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            std::swap(m_Args, args);
            for (auto&& argInfo : argLoadInfos) {
                m_ArgInfos.push_back(argInfo);
            }
            resultInfo = OperandLoadtimeInfo();
            executor.attach(this, &EchoExp::Execute);
            return true;
        }
    private:
        int Execute(BraceRuntime& runtime, VariableInfo& gvars, VariableInfo& lvars)const
        {
            for (auto&& p : m_Args) {
                if (!p.isNull())
                    p(runtime, gvars, lvars);
            }
            std::stringstream ss;
            for (auto&& info : m_ArgInfos) {
                if (info.Type != BRACE_DATA_TYPE_UNKNOWN) {
                    if (info.IsGlobal)
                        ss << VarGetStr(gvars, info.Type, info.VarIndex);
                    else
                        ss << VarGetStr(lvars, info.Type, info.VarIndex);
                }
            }
            LogInfo(ss.str());
            return BRACE_FLOW_CONTROL_NORMAL;
        }
    private:
        std::vector<BraceApiExecutor> m_Args;
        std::vector<OperandRuntimeInfo> m_ArgInfos;
    };

    class IfExp final : public AbstractBraceApi
    {
    public:
        IfExp(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter), m_Clauses()
        {
        }
    protected:
        virtual bool LoadFunction([[maybe_unused]] const FuncInfo& curFunc, const DslData::FunctionData& funcData, [[maybe_unused]] OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            if (funcData.IsHighOrder()) {
                auto* cond = funcData.GetLowerOrderFunction().GetParam(0);
                OperandLoadtimeInfo loadInfo;
                Clause item;
                item.Condition = LoadHelper(*cond, loadInfo);
                item.ConditionInfo = loadInfo;
                PushBlock();
                for (int ix = 0; ix < funcData.GetParamNum(); ++ix) {
                    OperandLoadtimeInfo argLoadInfo;
                    auto statement = LoadHelper(*funcData.GetParam(ix), argLoadInfo);
                    if (!statement.isNull())
                        item.Statements.push_back(std::move(statement));
                }
                item.ObjVars = CurBlockObjVars();
                PopBlock();
                m_Clauses.push_back(std::move(item));
                executor.attach(this, &IfExp::Execute);
            }
            else {
                //error
                std::stringstream ss;
                ss << "BraceScript error, " << funcData.GetId() << " line " << funcData.GetLine();
                LogError(ss.str());
            }
            return true;
        }
        virtual bool LoadStatement([[maybe_unused]] const FuncInfo& curFunc, const DslData::StatementData& data, [[maybe_unused]] OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            //if(exp) func(args);
            int funcNum = data.GetFunctionNum();
            if (funcNum == 2) {
                auto* first = data.GetFirst()->AsFunction();
                if (!first->HaveStatement() && !first->HaveExternScript()) {
                    auto* second = data.GetSecond();
                    auto* secondVal = second->AsValue();
                    auto* secondFunc = second->AsFunction();
                    if (nullptr != secondVal || (nullptr != secondFunc && secondFunc->HaveId() && !secondFunc->HaveStatement() && !secondFunc->HaveExternScript())) {
                        Clause item;
                        if (first->GetParamNum() > 0) {
                            auto* cond = first->GetParam(0);
                            OperandLoadtimeInfo loadInfo;
                            item.Condition = LoadHelper(*cond, loadInfo);
                            item.ConditionInfo = loadInfo;
                        }
                        else {
                            //error
                            std::stringstream ss;
                            ss << "BraceScript error, " << first->GetId() << " line " << first->GetLine();
                            LogError(ss.str());
                        }
                        OperandLoadtimeInfo argLoadInfo;
                        auto statement = LoadHelper(*second, argLoadInfo);
                        if (!statement.isNull())
                            item.Statements.push_back(std::move(statement));
                        m_Clauses.push_back(std::move(item));
                        executor.attach(this, &IfExp::Execute);
                        return true;
                    }
                }
            }
            //standard if
            for (int ix = 0; ix < data.GetFunctionNum(); ++ix) {
                auto* fd = data.GetFunction(ix);
                auto* fData = fd->AsFunction();
                if (fData->GetId() == "if" || fData->GetId() == "elseif" || fData->GetId() == "elif") {
                    Clause item;
                    if (fData->IsHighOrder() && fData->GetLowerOrderFunction().GetParamNum() > 0) {
                        auto* cond = fData->GetLowerOrderFunction().GetParam(0);
                        OperandLoadtimeInfo loadInfo;
                        item.Condition = LoadHelper(*cond, loadInfo);
                        item.ConditionInfo = loadInfo;
                    }
                    else {
                        //error
                        std::stringstream ss;
                        ss << "BraceScript error, " << fData->GetId() << " line " << fData->GetLine();
                        LogError(ss.str());
                    }
                    PushBlock();
                    for (int iix = 0; iix < fData->GetParamNum(); ++iix) {
                        OperandLoadtimeInfo argLoadInfo;
                        auto statement = LoadHelper(*fData->GetParam(iix), argLoadInfo);
                        if (!statement.isNull())
                            item.Statements.push_back(std::move(statement));
                    }
                    item.ObjVars = CurBlockObjVars();
                    PopBlock();
                    m_Clauses.push_back(std::move(item));
                }
                else if (fData->GetId() == "else") {
                    if (fData != data.GetLast()) {
                        //error
                        std::stringstream ss;
                        ss << "BraceScript error, " << fData->GetId() << " line " << fData->GetLine();
                        LogError(ss.str());
                    }
                    else {
                        Clause item;
                        PushBlock();
                        for (int iix = 0; iix < fData->GetParamNum(); ++iix) {
                            OperandLoadtimeInfo argLoadInfo;
                            auto statement = LoadHelper(*fData->GetParam(iix), argLoadInfo);
                            if (!statement.isNull())
                                item.Statements.push_back(std::move(statement));
                        }
                        item.ObjVars = CurBlockObjVars();
                        PopBlock();
                        m_Clauses.push_back(std::move(item));
                    }
                }
                else {
                    //error
                    std::stringstream ss;
                    ss << "BraceScript error, " << fData->GetId() << " line " << fData->GetLine();
                    LogError(ss.str());
                }
            }
            executor.attach(this, &IfExp::Execute);
            return true;
        }
    private:
        int Execute(BraceRuntime& runtime, VariableInfo& gvars, VariableInfo& lvars)const
        {
            int ct = static_cast<int>(m_Clauses.size());
            for (int ix = 0; ix < ct; ++ix) {
                auto& clause = m_Clauses[ix];
                if (!clause.Condition.isNull())
                    clause.Condition(runtime, gvars, lvars);
                if (VarGetBoolean(clause.ConditionInfo.IsGlobal ? gvars : lvars, clause.ConditionInfo.Type, clause.ConditionInfo.VarIndex)) {
                    for (auto&& statement : clause.Statements) {
                        int v = statement(runtime, gvars, lvars);
                        if (runtime.IsForceQuit())
                            break;
                        if (v != BRACE_FLOW_CONTROL_NORMAL) {
                            FreeObjVars(lvars, clause.ObjVars);
                            return v;
                        }
                    }
                    FreeObjVars(lvars, clause.ObjVars);
                    break;
                }
                else if (ix == ct - 1 && clause.ConditionInfo.Type == BRACE_DATA_TYPE_UNKNOWN) {
                    for (auto&& statement : clause.Statements) {
                        int v = statement(runtime, gvars, lvars);
                        if (runtime.IsForceQuit())
                            break;
                        if (v != BRACE_FLOW_CONTROL_NORMAL) {
                            FreeObjVars(lvars, clause.ObjVars);
                            return v;
                        }
                    }
                    FreeObjVars(lvars, clause.ObjVars);
                    break;
                }
            }
            return BRACE_FLOW_CONTROL_NORMAL;
        }
    private:
        struct Clause
        {
            BraceApiExecutor Condition;
            OperandRuntimeInfo ConditionInfo;
            std::vector<BraceApiExecutor> Statements;
            std::vector<int> ObjVars;
        };

        std::vector<Clause> m_Clauses;
    };
    class TryExp final : public AbstractBraceApi
    {
    public:
        TryExp(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter), m_Try(), m_Catch(), m_Finally(), m_CatchVarIndex(INVALID_INDEX), m_HasCatch(false), m_HasFinally(false)
        {
        }
    protected:
        virtual bool LoadStatement([[maybe_unused]] const FuncInfo& curFunc, const DslData::StatementData& data, [[maybe_unused]] OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            int num = data.GetFunctionNum();
            for (int ix = 0; ix < num; ++ix) {
                auto* fd = data.GetFunction(ix);
                auto* fData = nullptr != fd ? fd->AsFunction() : nullptr;
                if (nullptr == fData) {
                    LogSyntaxError(*fd);
                    continue;
                }
                const std::string& id = fData->GetId();
                if (id == "try") {
                    if (ix != 0 || HasClauseArguments(*fData)) {
                        LogSyntaxError(*fData);
                    }
                    else {
                        LoadBlock(*fData, m_Try);
                    }
                }
                else if (id == "catch") {
                    if (m_HasCatch || m_HasFinally) {
                        LogSyntaxError(*fData);
                    }
                    else {
                        m_HasCatch = true;
                        if (fData->IsHighOrder()) {
                            auto& lower = fData->GetLowerOrderFunction();
                            int paramNum = lower.GetParamNum();
                            if (paramNum == 1) {
                                const std::string& varId = lower.GetParamId(0);
                                if (!varId.empty() && varId[0] == '$') {
                                    auto* varInfo = GetVarInfo(varId);
                                    if (nullptr != varInfo) {
                                        if (varInfo->Type == BRACE_DATA_TYPE_STRING)
                                            m_CatchVarIndex = varInfo->VarIndex;
                                        else
                                            LogSyntaxError(*fData);
                                    }
                                    else {
                                        m_CatchVarIndex = AllocVariable(varId, BRACE_DATA_TYPE_STRING, PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ);
                                    }
                                }
                                else {
                                    LogSyntaxError(*fData);
                                }
                            }
                            else if (paramNum > 1) {
                                LogSyntaxError(*fData);
                            }
                        }
                        LoadBlock(*fData, m_Catch);
                    }
                }
                else if (id == "finally") {
                    if (m_HasFinally || ix != num - 1 || HasClauseArguments(*fData)) {
                        LogSyntaxError(*fData);
                    }
                    else {
                        m_HasFinally = true;
                        LoadBlock(*fData, m_Finally);
                    }
                }
                else {
                    LogSyntaxError(*fData);
                }
            }
            if (!m_HasCatch && !m_HasFinally) {
                LogSyntaxError(data);
            }
            executor.attach(this, &TryExp::Execute);
            return true;
        }
    private:
        struct Block final
        {
            std::vector<BraceApiExecutor> Statements;
            std::vector<int> ObjVars;
        };
    private:
        static bool HasClauseArguments(const DslData::FunctionData& data)
        {
            return data.IsHighOrder() && data.GetLowerOrderFunction().GetParamNum() != 0;
        }
        void LoadBlock(const DslData::FunctionData& data, Block& block)
        {
            PushBlock();
            for (int ix = 0; ix < data.GetParamNum(); ++ix) {
                OperandLoadtimeInfo loadInfo;
                auto statement = LoadHelper(*data.GetParam(ix), loadInfo);
                if (!statement.isNull())
                    block.Statements.push_back(std::move(statement));
            }
            block.ObjVars = CurBlockObjVars();
            PopBlock();
        }
        static int ExecuteBlock(BraceRuntime& runtime, VariableInfo& gvars, VariableInfo& lvars, const Block& block)
        {
            if (runtime.IsForceQuit()) {
                FreeObjVars(lvars, block.ObjVars);
                return BRACE_FLOW_CONTROL_NORMAL;
            }
            for (auto&& statement : block.Statements) {
                int flow = statement(runtime, gvars, lvars);
                if (flow == BRACE_FLOW_CONTROL_NORMAL && runtime.HasScriptError())
                    flow = BRACE_FLOW_CONTROL_EXCEPTION;
                if (runtime.IsForceQuit()) {
                    FreeObjVars(lvars, block.ObjVars);
                    return flow;
                }
                if (flow != BRACE_FLOW_CONTROL_NORMAL) {
                    FreeObjVars(lvars, block.ObjVars);
                    return flow;
                }
            }
            FreeObjVars(lvars, block.ObjVars);
            return BRACE_FLOW_CONTROL_NORMAL;
        }
        int Execute(BraceRuntime& runtime, VariableInfo& gvars, VariableInfo& lvars)const
        {
            int pendingFlow = ExecuteBlock(runtime, gvars, lvars, m_Try);
            bool hasPendingError = pendingFlow == BRACE_FLOW_CONTROL_EXCEPTION;
            std::string pendingError;
            if (hasPendingError) {
                pendingError = runtime.GetScriptError();
                runtime.ClearScriptError();
                if (m_HasCatch) {
                    if (m_CatchVarIndex != INVALID_INDEX)
                        VarSetString(lvars, m_CatchVarIndex, pendingError);
                    bool hadCurrentError = runtime.HasCurrentScriptError();
                    std::string previousError = hadCurrentError ? runtime.GetCurrentScriptError() : std::string();
                    runtime.SetCurrentScriptError(pendingError);
                    pendingFlow = ExecuteBlock(runtime, gvars, lvars, m_Catch);
                    if (hadCurrentError)
                        runtime.SetCurrentScriptError(previousError);
                    else
                        runtime.ClearCurrentScriptError();
                    hasPendingError = pendingFlow == BRACE_FLOW_CONTROL_EXCEPTION;
                    if (hasPendingError) {
                        pendingError = runtime.GetScriptError();
                        runtime.ClearScriptError();
                    }
                }
            }
            if (m_HasFinally) {
                int finallyFlow = ExecuteBlock(runtime, gvars, lvars, m_Finally);
                if (finallyFlow == BRACE_FLOW_CONTROL_EXCEPTION) {
                    pendingFlow = finallyFlow;
                    hasPendingError = true;
                    pendingError = runtime.GetScriptError();
                }
                else if (finallyFlow != BRACE_FLOW_CONTROL_NORMAL) {
                    pendingFlow = finallyFlow;
                    hasPendingError = false;
                    pendingError.clear();
                }
                else if (hasPendingError) {
                    pendingFlow = BRACE_FLOW_CONTROL_EXCEPTION;
                }
            }
            if (hasPendingError) {
                pendingFlow = BRACE_FLOW_CONTROL_EXCEPTION;
                if (!runtime.HasScriptError())
                    runtime.SetScriptError(pendingError);
            }
            return pendingFlow;
        }
        void LogSyntaxError(const DslData::ISyntaxComponent& syntax)const
        {
            std::stringstream ss;
            ss << "BraceScript error, " << syntax.GetId() << " line " << syntax.GetLine();
            LogError(ss.str());
        }
    private:
        Block m_Try;
        Block m_Catch;
        Block m_Finally;
        int m_CatchVarIndex;
        bool m_HasCatch;
        bool m_HasFinally;
    };
    class WhileExp final : public AbstractBraceApi
    {
    public:
        WhileExp(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter), m_Condition(), m_ConditionInfo(), m_Statements()
        {
        }
    protected:
        virtual bool LoadFunction([[maybe_unused]] const FuncInfo& curFunc, const DslData::FunctionData& funcData, [[maybe_unused]] OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            if (funcData.IsHighOrder()) {
                auto* cond = funcData.GetLowerOrderFunction().GetParam(0);
                OperandLoadtimeInfo loadInfo;
                m_Condition = LoadHelper(*cond, loadInfo);
                m_ConditionInfo = loadInfo;
                PushBlock();
                for (int ix = 0; ix < funcData.GetParamNum(); ++ix) {
                    OperandLoadtimeInfo argLoadInfo;
                    auto statement = LoadHelper(*funcData.GetParam(ix), argLoadInfo);
                    if (!statement.isNull())
                        m_Statements.push_back(std::move(statement));
                }
                m_ObjVars = CurBlockObjVars();
                PopBlock();
                executor.attach(this, &WhileExp::Execute);
            }
            else {
                //error
                std::stringstream ss;
                ss << "BraceScript error, " << funcData.GetId() << " line " << funcData.GetLine();
                LogError(ss.str());
            }
            return true;
        }
        virtual bool LoadStatement([[maybe_unused]] const FuncInfo& curFunc, const DslData::StatementData& data, [[maybe_unused]] OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            //while(exp) func(args);
            if (data.GetFunctionNum() == 2) {
                auto* first = data.GetFirst()->AsFunction();
                if (!first->HaveStatement() && !first->HaveExternScript()) {
                    auto* second = data.GetSecond();
                    auto* secondVal = second->AsValue();
                    auto* secondFunc = second->AsFunction();
                    if (nullptr != secondVal || (nullptr != secondFunc && secondFunc->HaveId() && !secondFunc->HaveStatement() && !secondFunc->HaveExternScript())) {
                        if (first->GetParamNum() > 0) {
                            auto* cond = first->GetParam(0);
                            OperandLoadtimeInfo loadInfo;
                            m_Condition = LoadHelper(*cond, loadInfo);
                            m_ConditionInfo = loadInfo;
                        }
                        else {
                            //error
                            std::stringstream ss;
                            ss << "BraceScript error, " << first->GetId() << " line " << first->GetLine();
                            LogError(ss.str());
                        }
                        OperandLoadtimeInfo argLoadInfo;
                        auto statement = LoadHelper(*second, argLoadInfo);
                        if (!statement.isNull())
                            m_Statements.push_back(std::move(statement));
                        executor.attach(this, &WhileExp::Execute);
                        return true;
                    }
                }
            }
            return false;
        }
    private:
        int Execute(BraceRuntime& runtime, VariableInfo& gvars, VariableInfo& lvars)const
        {
            for (; ; ) {
                if (!m_Condition.isNull())
                    m_Condition(runtime, gvars, lvars);
                if (VarGetBoolean(m_ConditionInfo.IsGlobal ? gvars : lvars, m_ConditionInfo.Type, m_ConditionInfo.VarIndex)) {
                    for (auto&& statement : m_Statements) {
                        int v = statement(runtime, gvars, lvars);
                        if (runtime.IsForceQuit()) {
                            FreeObjVars(lvars, m_ObjVars);
                            return v;
                        }
                        if (v == BRACE_FLOW_CONTROL_CONTINUE) {
                            break;
                        }
                        else if (v != BRACE_FLOW_CONTROL_NORMAL) {
                            FreeObjVars(lvars, m_ObjVars);
                            if (v == BRACE_FLOW_CONTROL_BREAK)
                                return BRACE_FLOW_CONTROL_NORMAL;
                            return v;
                        }
                    }
                }
                else {
                    break;
                }
            }
            FreeObjVars(lvars, m_ObjVars);
            return BRACE_FLOW_CONTROL_NORMAL;
        }
    private:
        BraceApiExecutor m_Condition;
        OperandRuntimeInfo m_ConditionInfo;
        std::vector<BraceApiExecutor> m_Statements;
        std::vector<int> m_ObjVars;
    };
    class LoopExp final : public AbstractBraceApi
    {
    public:
        LoopExp(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter), m_IteratorIndex(INVALID_INDEX), m_Count(), m_CountInfo(), m_Statements()
        {
        }
    protected:
        virtual bool LoadFunction([[maybe_unused]] const FuncInfo& curFunc, const DslData::FunctionData& funcData, [[maybe_unused]] OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            if (funcData.IsHighOrder()) {
                auto* count = funcData.GetLowerOrderFunction().GetParam(0);
                OperandLoadtimeInfo loadInfo;
                m_Count = LoadHelper(*count, loadInfo);
                m_CountInfo = loadInfo;
                PushBlock();
                m_IteratorIndex = AllocVariable("$$", loadInfo.Type, loadInfo.ObjectTypeId);
                for (int ix = 0; ix < funcData.GetParamNum(); ++ix) {
                    OperandLoadtimeInfo argLoadInfo;
                    auto statement = LoadHelper(*funcData.GetParam(ix), argLoadInfo);
                    if (!statement.isNull())
                        m_Statements.push_back(std::move(statement));
                }
                m_ObjVars = CurBlockObjVars();
                PopBlock();
                executor.attach(this, &LoopExp::Execute);
            }
            else {
                //error
                std::stringstream ss;
                ss << "BraceScript error, " << funcData.GetId() << " line " << funcData.GetLine();
                LogError(ss.str());
            }
            return true;
        }
        virtual bool LoadStatement([[maybe_unused]] const FuncInfo& curFunc, const DslData::StatementData& data, [[maybe_unused]] OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            //loop(exp) func(args);
            if (data.GetFunctionNum() == 2) {
                auto* first = data.GetFirst()->AsFunction();
                if (!first->HaveStatement() && !first->HaveExternScript()) {
                    auto* second = data.GetSecond();
                    auto* secondVal = second->AsValue();
                    auto* secondFunc = second->AsFunction();
                    if (nullptr != secondVal || (nullptr != secondFunc && secondFunc->HaveId() && !secondFunc->HaveStatement() && !secondFunc->HaveExternScript())) {
                        if (first->GetParamNum() > 0) {
                            auto* exp = first->GetParam(0);
                            OperandLoadtimeInfo loadInfo;
                            m_Count = LoadHelper(*exp, loadInfo);
                            m_CountInfo = loadInfo;
                            PushBlock();
                            m_IteratorIndex = AllocVariable("$$", loadInfo.Type, loadInfo.ObjectTypeId);
                            OperandLoadtimeInfo argLoadInfo;
                            auto statement = LoadHelper(*second, argLoadInfo);
                            if (!statement.isNull())
                                m_Statements.push_back(std::move(statement));
                            m_ObjVars = CurBlockObjVars();
                            PopBlock();
                            executor.attach(this, &LoopExp::Execute);
                            return true;
                        }
                    }
                }
            }
            //error
            std::stringstream ss;
            ss << "BraceScript error, " << data.GetId() << " line " << data.GetLine();
            return false;
        }
    private:
        int Execute(BraceRuntime& runtime, VariableInfo& gvars, VariableInfo& lvars)const
        {
            if (!m_Count.isNull())
                m_Count(runtime, gvars, lvars);
            long ct = static_cast<long>(VarGetI64(m_CountInfo.IsGlobal ? gvars : lvars, m_CountInfo.Type, m_CountInfo.VarIndex));
            for (int i = 0; i < ct; ++i) {
                VarSetI64(lvars, m_CountInfo.Type, m_IteratorIndex, i);
                for (auto&& statement : m_Statements) {
                    int v = statement(runtime, gvars, lvars);
                    if (runtime.IsForceQuit()) {
                        FreeObjVars(lvars, m_ObjVars);
                        return v;
                    }
                    if (v == BRACE_FLOW_CONTROL_CONTINUE) {
                        break;
                    }
                    else if (v != BRACE_FLOW_CONTROL_NORMAL) {
                        FreeObjVars(lvars, m_ObjVars);
                        if (v == BRACE_FLOW_CONTROL_BREAK)
                            return BRACE_FLOW_CONTROL_NORMAL;
                        return v;
                    }
                }
            }
            FreeObjVars(lvars, m_ObjVars);
            return BRACE_FLOW_CONTROL_NORMAL;
        }
    private:
        int m_IteratorIndex;
        BraceApiExecutor m_Count;
        OperandRuntimeInfo m_CountInfo;
        std::vector<BraceApiExecutor> m_Statements;
        std::vector<int> m_ObjVars;
    };
    class ForEachValueExp final : public AbstractBraceApi
    {
    public:
        ForEachValueExp(BraceCodeStructure& interpreter) :AbstractBraceApi(interpreter), m_IteratorIsUnsigned(false), m_IteratorIndex(INVALID_INDEX), m_Elements(), m_ElementInfos(), m_Statements()
        {
        }
    protected:
        virtual bool LoadFunction([[maybe_unused]] const FuncInfo& curFunc, const DslData::FunctionData& funcData, [[maybe_unused]] OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            int iteratorType = BRACE_DATA_TYPE_UNKNOWN;
            int iteratorObjTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
            if (funcData.IsHighOrder()) {
                auto& callData = funcData.GetLowerOrderFunction();
                int num = callData.GetParamNum();
                bool typeMatch = true;
                int type = BRACE_DATA_TYPE_UNKNOWN;
                int objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                for (int ix = 0; ix < num; ++ix) {
                    auto* exp = callData.GetParam(ix); OperandLoadtimeInfo elemLoadInfo;
                    auto e = LoadHelper(*exp, elemLoadInfo);
                    if (elemLoadInfo.Type != BRACE_DATA_TYPE_UNKNOWN) {
                        if (type == BRACE_DATA_TYPE_UNKNOWN) {
                            type = elemLoadInfo.Type;
                            objTypeId = elemLoadInfo.ObjectTypeId;
                        }
                        else if (type != elemLoadInfo.Type || objTypeId != elemLoadInfo.ObjectTypeId) {
                            typeMatch = false;
                        }
                    }
                    else {
                        typeMatch = false;
                    }
                    m_Elements.push_back(std::move(e));
                    m_ElementInfos.push_back(elemLoadInfo);
                }
                iteratorType = type;
                iteratorObjTypeId = objTypeId;
                if (!typeMatch) {
                    std::stringstream ss;
                    ss << "BraceScript error, foreachvalue list type dismatch, " << callData.GetId() << " line " << callData.GetLine();
                    LogError(ss.str());
                    return false;
                }
            }
            PushBlock();
            m_IteratorIsUnsigned = IsUnsignedType(iteratorType);
            m_IteratorIndex = AllocVariable("$$", iteratorType, iteratorObjTypeId);
            if (funcData.HaveStatement()) {
                int fnum = funcData.GetParamNum();
                for (int ix = 0; ix < fnum; ++ix) {
                    OperandLoadtimeInfo argLoadInfo;
                    auto statement = LoadHelper(*funcData.GetParam(ix), argLoadInfo);
                    if (!statement.isNull())
                        m_Statements.push_back(std::move(statement));
                }
            }
            m_ObjVars = CurBlockObjVars();
            PopBlock();
            executor.attach(this, &ForEachValueExp::Execute);
            return true;
        }
        virtual bool LoadStatement([[maybe_unused]] const FuncInfo& curFunc, const DslData::StatementData& data, [[maybe_unused]] OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor) override
        {
            //foreachvalue(exp1,exp2,...) func(args);
            if (data.GetFunctionNum() == 2) {
                auto* first = data.GetFirst()->AsFunction();
                if (!first->HaveStatement() && !first->HaveExternScript()) {
                    auto* second = data.GetSecond();
                    auto* secondVal = second->AsValue();
                    auto* secondFunc = second->AsFunction();
                    if (nullptr != secondVal || (nullptr != secondFunc && secondFunc->HaveId() && !secondFunc->HaveStatement() && !secondFunc->HaveExternScript())) {
                        int num = first->GetParamNum();
                        if (num > 0) {
                            bool typeMatch = true;
                            int type = BRACE_DATA_TYPE_UNKNOWN;
                            int objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                            for (int ix = 0; ix < num; ++ix) {
                                auto* exp = first->GetParam(ix);
                                OperandLoadtimeInfo elemLoadInfo;
                                auto e = LoadHelper(*exp, elemLoadInfo);
                                if (elemLoadInfo.Type != BRACE_DATA_TYPE_UNKNOWN) {
                                    if (type == BRACE_DATA_TYPE_UNKNOWN) {
                                        type = elemLoadInfo.Type;
                                        objTypeId = elemLoadInfo.ObjectTypeId;
                                    }
                                    else if (type != elemLoadInfo.Type || objTypeId != elemLoadInfo.ObjectTypeId) {
                                        typeMatch = false;
                                    }
                                }
                                else {
                                    typeMatch = false;
                                }
                                m_Elements.push_back(std::move(e));
                                m_ElementInfos.push_back(elemLoadInfo);
                            }
                            if (!typeMatch) {
                                std::stringstream ss;
                                ss << "BraceScript error, foreachvalue list type dismatch, " << first->GetId() << " line " << first->GetLine();
                                LogError(ss.str());
                                return false;
                            }
                            PushBlock();
                            m_IteratorIndex = AllocVariable("$$", type, objTypeId);
                            OperandLoadtimeInfo argLoadInfo;
                            auto statement = LoadHelper(*second, argLoadInfo);
                            if (!statement.isNull())
                                m_Statements.push_back(std::move(statement));
                            m_ObjVars = CurBlockObjVars();
                            PopBlock();
                            executor.attach(this, &ForEachValueExp::Execute);
                            return true;
                        }
                    }
                }
            }
            //error
            std::stringstream ss;
            ss << "BraceScript error, " << data.GetId() << " line " << data.GetLine();
            LogError(ss.str());
            return false;
        }
    private:
        int Execute(BraceRuntime& runtime, VariableInfo& gvars, VariableInfo& lvars)const
        {
            for (int ix = 0; ix < static_cast<int>(m_Elements.size()); ++ix) {
                auto& elem = m_Elements[ix];
                if (!elem.isNull())
                    elem(runtime, gvars, lvars);
            }
            for (int ix = 0; ix < static_cast<int>(m_ElementInfos.size()); ++ix) {
                auto& info = m_ElementInfos[ix];
                auto* pvars = &lvars;
                if (info.IsGlobal)
                    pvars = &gvars;
                switch (info.Type) {
                case BRACE_DATA_TYPE_OBJECT: {
                    auto& v = VarGetObject(*pvars, info.VarIndex);
                    VarSetObject(lvars, m_IteratorIndex, v);
                }break;
                case BRACE_DATA_TYPE_STRING: {
                    auto& v = VarGetString(*pvars, info.VarIndex);
                    VarSetString(lvars, m_IteratorIndex, v);
                }break;
                default: {
                    if (m_IteratorIsUnsigned) {
                        auto v = VarGetU64(*pvars, info.Type, info.VarIndex);
                        VarSetU64(lvars, info.Type, m_IteratorIndex, v);
                    }
                    else {
                        auto v = VarGetI64(*pvars, info.Type, info.VarIndex);
                        VarSetI64(lvars, info.Type, m_IteratorIndex, v);
                    }
                }break;
                }
                for (auto&& statement : m_Statements) {
                    int v = statement(runtime, gvars, lvars);
                    if (runtime.IsForceQuit()) {
                        FreeObjVars(lvars, m_ObjVars);
                        return v;
                    }
                    if (v == BRACE_FLOW_CONTROL_CONTINUE) {
                        break;
                    }
                    else if (v != BRACE_FLOW_CONTROL_NORMAL) {
                        FreeObjVars(lvars, m_ObjVars);
                        if (v == BRACE_FLOW_CONTROL_BREAK)
                            return BRACE_FLOW_CONTROL_NORMAL;
                        return v;
                    }
                }
            }
            FreeObjVars(lvars, m_ObjVars);
            return BRACE_FLOW_CONTROL_NORMAL;
        }
    private:
        bool m_IteratorIsUnsigned;
        int m_IteratorIndex;
        std::vector<BraceApiExecutor> m_Elements;
        std::vector<OperandRuntimeInfo> m_ElementInfos;
        std::vector<BraceApiExecutor> m_Statements;
        std::vector<int> m_ObjVars;
    };
}

#include "BraceScript_ArithUnit.inl"

namespace Brace
{
    OperandTypeInfo OperandLoadtimeInfo::GetLoadTimeRealType(const FuncInfo& curFunc) const
    {
        if (Type == BRACE_DATA_TYPE_REF) {
            auto& ri = curFunc.VarInitInfo.ReferenceVars[VarIndex];
            return OperandTypeInfo(ri.Type, ri.ObjectTypeId, IsGlobal);
        }
        else {
            return OperandTypeInfo(Type, ObjectTypeId, IsGlobal);
        }
    }
    OperandTypeInfo OperandLoadtimeInfo::GetLoadTimeRealType(const VariableInfo& vars) const
    {
        if (Type == BRACE_DATA_TYPE_REF) {
            auto& ri = vars.ReferenceVars[VarIndex];
            return OperandTypeInfo(ri.Type, ri.ObjectTypeId, IsGlobal);
        }
        else {
            return OperandTypeInfo(Type, ObjectTypeId, IsGlobal);
        }
    }
    ReferenceInfo ReferenceInfo::BuildFromRuntimeInfo(const OperandRuntimeInfo& runtimeInfo, VariableInfo* vars)
    {
        if (runtimeInfo.Type == BRACE_DATA_TYPE_OBJECT) {
            return ReferenceInfo(runtimeInfo.Type, runtimeInfo.ObjectTypeId, runtimeInfo.VarIndex, vars);
        }
        else {
            return ReferenceInfo(runtimeInfo.Type, PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ, runtimeInfo.VarIndex, vars);
        }
    }

    int VariableInfo::AllocVariable(int type)
    {
        switch (type) {
        case BRACE_DATA_TYPE_BOOL:
        case BRACE_DATA_TYPE_INT8:
        case BRACE_DATA_TYPE_INT16:
        case BRACE_DATA_TYPE_INT32:
        case BRACE_DATA_TYPE_INT64:
        case BRACE_DATA_TYPE_UINT8:
        case BRACE_DATA_TYPE_UINT16:
        case BRACE_DATA_TYPE_UINT32:
        case BRACE_DATA_TYPE_UINT64:
        case BRACE_DATA_TYPE_FLOAT:
        case BRACE_DATA_TYPE_DOUBLE: {
            int ix = static_cast<int>(NumericVars.size());
            NumericValue nv{};
            NumericVars.push_back(nv);
            return ix;
        }
        case BRACE_DATA_TYPE_STRING: {
            int ix = static_cast<int>(StringVars.size());
            StringVars.push_back(std::string());
            return ix;
        }
        case BRACE_DATA_TYPE_OBJECT: {
            int ix = static_cast<int>(ObjectVars.size());
            ObjectVars.push_back(nullptr);
            return ix;
        }
        case BRACE_DATA_TYPE_REF: {
            int ix = static_cast<int>(ReferenceVars.size());
            ReferenceVars.push_back(ReferenceInfo());
            return ix;
        }
        }
        return INVALID_INDEX;
    }

    FuncInfo::FuncInfo() = default;
    FuncInfo::FuncInfo(const FuncInfo& other) = default;
    FuncInfo::FuncInfo(FuncInfo&& other) noexcept = default;
    FuncInfo::~FuncInfo() = default;

    VariableInfo* BraceRuntime::FramePool::Alloc(const FuncInfo& funcInfo)
    {
        VariableInfo* p = nullptr;
        if (m_Free.empty()) {
            p = new VariableInfo();
            m_Store.push_back(p);
        }
        else {
            p = m_Free.back();
            m_Free.pop_back();
        }
        *p = funcInfo.VarInitInfo;
        return p;
    }
    void BraceRuntime::FramePool::Recycle(VariableInfo* p)
    {
        m_Free.push_back(p);
    }
    BraceRuntime::FramePool::~FramePool()
    {
        for (auto* p : m_Store) {
            delete p;
        }
    }
    VariableInfo* BraceRuntime::AllocVariableInfo(const FuncInfo& funcInfo)
    {
        return m_FramePools[&funcInfo].Alloc(funcInfo);
    }
    void BraceRuntime::RecycleVariableInfo(const FuncInfo& funcInfo, VariableInfo* p)
    {
        m_FramePools[&funcInfo].Recycle(p);
    }

    BraceCodeStructure::BraceCodeStructure() :BraceCodeStructure(std::make_shared<BraceApiRegistry>())
    {
    }
    BraceCodeStructure::BraceCodeStructure(std::shared_ptr<BraceApiRegistry> registry) :m_ApiRegistry(std::move(registry)), m_HasWarn(false), m_HasError(false), m_NextUniqueId(0), m_LastBlockId(0), m_GlobalFunc(nullptr), m_LoadTypeInfo(nullptr), m_FailbackApi(nullptr), m_ContextObj(nullptr)
    {
        m_LoadTypeInfo = std::bind(&BraceCodeStructure::DoLoadTypeInfo, this, std::placeholders::_1, std::placeholders::_2);
        if (m_ApiRegistry->TryMarkInnerApisRegistered()) {
            RegisterInnerApis();
        }
        Init();
    }
    BraceCodeStructure::~BraceCodeStructure()
    {
        Release();
    }
    void BraceCodeStructure::Reset()
    {
        Release();
        Init();
    }
    void BraceCodeStructure::RegisterApi(const std::string& id, const std::string& doc, IBraceApiFactory* pApiFactory)
    {
        m_ApiRegistry->RegisterApi(id, doc, pApiFactory);
    }
    void BraceCodeStructure::RegisterApi(std::string&& id, std::string&& doc, IBraceApiFactory* pApiFactory)
    {
        m_ApiRegistry->RegisterApi(std::move(id), std::move(doc), pApiFactory);
    }
    const std::unordered_set<std::string>& BraceCodeStructure::GetLinqMethods()const
    {
        return m_ApiRegistry->GetLinqMethods();
    }
    void BraceCodeStructure::SetFailbackApi(AbstractBraceApi* pFailbackApi)
    {
        m_FailbackApi = pFailbackApi;
    }
    AbstractBraceApi* BraceCodeStructure::GetFailbackApi()const
    {
        return m_FailbackApi;
    }
    void BraceCodeStructure::SetContextObject(const std::shared_ptr<void>& pContext)
    {
        m_ContextObj = pContext;
    }
    const std::shared_ptr<void>& BraceCodeStructure::GetContextObject()const
    {
        return m_ContextObj;
    }

    int BraceCodeStructure::GetGlobalCodeNum()const
    {
        return nullptr != m_GlobalFunc ? static_cast<int>(m_GlobalFunc->Codes.size()) : INVALID_INDEX;
    }
    FuncInfo* BraceCodeStructure::GlobalFuncInfo()const
    {
        return m_GlobalFunc;
    }
    FuncInfo* BraceScript::GlobalFuncInfo()const
    {
        return m_CodeStructure->GlobalFuncInfo();
    }
    VariableInfo* BraceRuntime::GlobalVariables()const
    {
        const_cast<BraceRuntime*>(this)->SyncGlobalVariables();
        return m_GlobalVariables;
    }
    VariableInfo* BraceScript::GlobalVariables()const
    {
        return m_Runtime->GlobalVariables();
    }
    const FuncInfo* BraceRuntime::CurRuntimeFuncInfo()const
    {
        auto& runtimeStack = GetRuntimeStack();
        if (runtimeStack.empty()) {
            return m_CodeStructure->GlobalFuncInfo();
        }
        return runtimeStack.top().Func;
    }
    VariableInfo* BraceRuntime::CurRuntimeVariables()const
    {
        auto& runtimeStack = GetRuntimeStack();
        if (runtimeStack.empty()) {
            return m_GlobalVariables;
        }
        return runtimeStack.top().Variables;
    }
    void BraceRuntime::PushRuntimeStack(const FuncInfo* funcInfo)
    {
        auto& runtimeStack = GetRuntimeStack();
        RuntimeStackInfo rsi{};
        rsi.Func = funcInfo;
        rsi.Variables = AllocVariableInfo(*funcInfo);
        runtimeStack.push(std::move(rsi));
    }
    void BraceRuntime::PopRuntimeStack()
    {
        auto& runtimeStack = GetRuntimeStack();
        RuntimeStackInfo& info = runtimeStack.top();
        RecycleVariableInfo(*info.Func, info.Variables);
        runtimeStack.pop();
    }

    void BraceCodeStructure::AddSyntaxComponent(DslData::ISyntaxComponent* p)
    {
        m_AddedSyntaxComponents.push_back(p);
    }
    void BraceCodeStructure::AddApiInstance(IBraceApi* p)
    {
        m_ApiInstances.push_back(p);
    }
    IBraceApi* BraceCodeStructure::CreateApi(const std::string& name)
    {
        auto* factory = m_ApiRegistry->FindApiFactory(name);
        if (nullptr != factory) {
            auto* p = factory->Create(*this);
            if (p)
                AddApiInstance(p);
            return p;
        }
        else {
            return nullptr;
        }
    }

    void BraceCodeStructure::LogInfo(const std::string& info)
    {
        if (OnInfo)
            OnInfo(info);
    }
    void BraceCodeStructure::LogWarn(const std::string& warn)
    {
        m_HasWarn = true;
        if (OnWarn)
            OnWarn(warn);
    }
    void BraceCodeStructure::LogError(const std::string& error)
    {
        m_HasError = true;
        if (OnError)
            OnError(error);
    }
    int BraceCodeStructure::GetObjectTypeId(const DslData::ISyntaxComponent& typeSyntax)const
    {
        if (OnGetObjectTypeId)
            return OnGetObjectTypeId(typeSyntax, m_LoadTypeInfo);
        return PREDEFINED_BRACE_OBJECT_TYPE_UNKNOWN;
    }
    const char* BraceCodeStructure::GetObjectTypeName(int objTypeId)const
    {
        if (OnGetObjectTypeName)
            return OnGetObjectTypeName(objTypeId);
        return "unknown";
    }
    ParamTypeInfo BraceCodeStructure::ParseParamTypeInfo(const DslData::ISyntaxComponent& syntax)const
    {
        //&typename<:typeparams:>
        ParamTypeInfo tinfo{};
        if (syntax.GetSyntaxType() == DslData::ISyntaxComponent::TYPE_FUNCTION) {
            auto& funcData = static_cast<const DslData::FunctionData&>(syntax);
            if (funcData.GetId() == "&") {
                tinfo.IsRef = true;
                auto* pTypeDesc = funcData.GetParam(0);
                if (pTypeDesc->GetSyntaxType() == DslData::ISyntaxComponent::TYPE_FUNCTION) {
                    auto& tfuncData = static_cast<const DslData::FunctionData&>(*pTypeDesc);
                    if (tfuncData.GetParamClassUnmasked() == DslData::FunctionData::PARAM_CLASS_ANGLE_BRACKET_COLON) {
                        tinfo.Type = GetDataType(tfuncData.GetId());
                        tinfo.ObjectTypeId = GetObjectTypeId(tfuncData);
                    }
                    else {
                        //decltype(exp)
                        tinfo.Type = BRACE_DATA_TYPE_OBJECT;
                        tinfo.ObjectTypeId = GetObjectTypeId(tfuncData);
                    }
                }
                else if (pTypeDesc->GetSyntaxType() == DslData::ISyntaxComponent::TYPE_VALUE) {
                    tinfo.Type = GetDataType(pTypeDesc->GetId());
                    if (IsObjectType(tinfo.Type))
                        tinfo.ObjectTypeId = GetObjectTypeId(*pTypeDesc);
                    else
                        tinfo.ObjectTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                }
            }
            else if (funcData.GetParamClassUnmasked() == DslData::FunctionData::PARAM_CLASS_ANGLE_BRACKET_COLON) {
                tinfo.Type = GetDataType(funcData.GetId());
                tinfo.ObjectTypeId = GetObjectTypeId(funcData);
                tinfo.IsRef = false;
            }
            else {
                //decltype(exp)
                tinfo.Type = BRACE_DATA_TYPE_OBJECT;
                tinfo.ObjectTypeId = GetObjectTypeId(funcData);
                tinfo.IsRef = false;
            }
        }
        else if (syntax.GetSyntaxType() == DslData::ISyntaxComponent::TYPE_VALUE) {
            tinfo.Type = GetDataType(syntax.GetId());
            if (IsObjectType(tinfo.Type))
                tinfo.ObjectTypeId = GetObjectTypeId(syntax);
            else
                tinfo.ObjectTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
            tinfo.IsRef = false;
        }
        return tinfo;
    }
    bool BraceCodeStructure::CanAssign(int destType, int destObjTypeId, int srcType, int srcObjTypeId) const
    {
        if (destType == BRACE_DATA_TYPE_OBJECT && srcType == BRACE_DATA_TYPE_OBJECT) {
            if (destObjTypeId == srcObjTypeId || srcObjTypeId == PREDEFINED_BRACE_OBJECT_TYPE_NULL) {
                return true;
            }
            else if(OnObjectAssignCheck) {
                return OnObjectAssignCheck(destObjTypeId, srcObjTypeId);
            }
            else {
                return false;
            }
        }
        else {
            return Brace::CanAssign(destType, srcType);
        }
    }
    const FuncApiTypeInfo* BraceCodeStructure::GetFuncApiTypeInfo(const std::string& name)const
    {
        auto it = m_FuncApiTypeInfos.find(name);
        if (it != m_FuncApiTypeInfos.end()) {
            return &(it->second);
        }
        return nullptr;
    }
    FuncApiTypeInfo* BraceCodeStructure::GetFuncApiTypeInfo(const std::string& name)
    {
        auto it = m_FuncApiTypeInfos.find(name);
        if (it != m_FuncApiTypeInfos.end()) {
            return &(it->second);
        }
        return nullptr;
    }
    const FuncInfo* BraceCodeStructure::GetFuncInfo(const std::string& name)const
    {
        auto it = m_Funcs.find(name);
        if (it != m_Funcs.end())
            return &(it->second);
        return nullptr;
    }
    FuncInfo* BraceCodeStructure::GetFuncInfo(const std::string& name)
    {
        auto it = m_Funcs.find(name);
        if (it != m_Funcs.end())
            return &(it->second);
        return nullptr;
    }
    const FuncInfo* BraceCodeStructure::CurFuncInfo()const
    {
        if (m_FuncInfoStack.empty())
            return m_GlobalFunc;
        return m_FuncInfoStack.top();
    }
    FuncInfo* BraceCodeStructure::CurFuncInfo()
    {
        if (m_FuncInfoStack.empty())
            return m_GlobalFunc;
        return m_FuncInfoStack.top();
    }
    FuncInfo* BraceCodeStructure::PushFuncInfo(const std::string& name)
    {
        FuncInfo* p = GetOrAddFuncInfo(name);
        m_FuncInfoStack.push(p);
        PushBlock();
        return p;
    }
    void BraceCodeStructure::PopFuncInfo()
    {
        PopBlock();
        m_FuncInfoStack.pop();
    }
    int BraceCodeStructure::CurBlockId()const
    {
        if (m_LexicalScopeStack.empty())
            return 0;
        return m_LexicalScopeStack.back().BlockId;
    }
    const std::vector<int>& BraceCodeStructure::CurBlockObjVars()const
    {
        return m_LexicalScopeStack.back().ObjVars;
    }
    std::vector<int>& BraceCodeStructure::CurBlockObjVars()
    {
        return m_LexicalScopeStack.back().ObjVars;
    }
    const std::vector<Instruction>& BraceCodeStructure::CurBasicBlock()const
    {
        return m_LexicalScopeStack.back().BasicBlock;
    }
    std::vector<Instruction>& BraceCodeStructure::CurBasicBlock()
    {
        return m_LexicalScopeStack.back().BasicBlock;
    }
    void BraceCodeStructure::PushBlock()
    {
        ++m_LastBlockId;
        BlockInfo bi(m_LastBlockId);
        m_LexicalScopeStack.push_back(std::move(bi));
    }
    void BraceCodeStructure::PopBlock()
    {
        m_LexicalScopeStack.pop_back();
    }
    std::string BraceCodeStructure::CalcVarKey(const std::string& name, int blockId)const
    {
        std::string key = name + "__" + std::to_string(blockId);
        return key;
    }
    std::string BraceCodeStructure::CalcConstKey(int tok_type, const std::string& value)const
    {
        if (tok_type == DslData::ValueData::VALUE_TYPE_STRING) {
            return "\"" + value + "\"";
        }
        else if (tok_type == DslData::ValueData::VALUE_TYPE_DOLLAR_STRING) {
            return "$\"" + value + "\"";
        }
        else {
            return "[" + value + "]";
        }
    }
    int BraceCodeStructure::AllocGlobalVariable(const std::string& name, int type, int objTypeId)
    {
        auto it = m_GlobalFunc->VarTypeInfos.find(name);
        if (it == m_GlobalFunc->VarTypeInfos.end()) {
            int index = m_GlobalFunc->VarInitInfo.AllocVariable(type);
            m_GlobalFunc->VarTypeInfos.insert(std::make_pair(name, VarInfo(name, type, objTypeId, index)));
            return index;
        }
        else {
            return it->second.VarIndex;
        }
    }
    auto BraceCodeStructure::FindVariable(FuncInfo* curFunc, const std::string& name, std::string& key, [[maybe_unused]] int& level) const -> decltype(curFunc->VarTypeInfos.end())
    {
        key = CalcVarKey(name, CurBlockId());
        std::string fkey = key;
        int curLevel = static_cast<int>(m_LexicalScopeStack.size());
        decltype(curFunc->VarTypeInfos.end()) it;
        while (curLevel >= 0) {
            it = curFunc->VarTypeInfos.find(fkey);
            if (it != curFunc->VarTypeInfos.end())
                break;
            --curLevel;
            if (curLevel > 0)
                fkey = CalcVarKey(name, m_LexicalScopeStack[curLevel - 1].BlockId);
            else
                fkey = CalcVarKey(name, 0);
        }
        return it;
    }
    int BraceCodeStructure::AllocVariable(const std::string& name, int type, int objTypeId)
    {
        auto* curFunc = CurFuncInfo();
        std::string key = CalcVarKey(name, CurBlockId());
        auto it = curFunc->VarTypeInfos.find(key);
        if (it == curFunc->VarTypeInfos.end()) {
            int index = curFunc->VarInitInfo.AllocVariable(type);
            curFunc->VarTypeInfos.insert(std::make_pair(key, VarInfo(name, type, objTypeId, index)));
            if (type == BRACE_DATA_TYPE_OBJECT && !m_LexicalScopeStack.empty()) {
                auto& bi = m_LexicalScopeStack.back();
                bi.ObjVars.push_back(index);
            }
            return index;
        }
        else {
            std::stringstream ss;
            ss << "INTERNAL BraceScript error, duplicated var: " << name << " type: " << GetDataTypeName(type) << " obj type id: " << GetObjectTypeName(objTypeId) << " exists var index: " << it->second.VarIndex;
            LogError(ss.str());
            return it->second.VarIndex;
        }
    }
    int BraceCodeStructure::AllocConst(int tok_type, const std::string& value, int& type, int& objTypeId)
    {
        std::string key = CalcConstKey(tok_type, value);
        auto* curFunc = GlobalFuncInfo();
        auto it = curFunc->VarTypeInfos.find(key);
        if (it == curFunc->VarTypeInfos.end()) {
            int index = INVALID_INDEX;
            type = BRACE_DATA_TYPE_UNKNOWN;
            switch (tok_type) {
            case DslData::ValueData::VALUE_TYPE_IDENTIFIER:
                if (value == "true" || value == "false") {
                    type = BRACE_DATA_TYPE_BOOL;
                    objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                    index = curFunc->VarInitInfo.AllocVariable(type);
                    curFunc->VarInitInfo.NumericVars[index].BoolVal = value == "true";
                }
                else if (value == "null") {
                    type = BRACE_DATA_TYPE_OBJECT;
                    objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NULL;
                    index = curFunc->VarInitInfo.AllocVariable(type);
                    curFunc->VarInitInfo.ObjectVars[index] = nullptr;
                }
                break;
            case DslData::ValueData::VALUE_TYPE_DOLLAR_STRING:
                type = BRACE_DATA_TYPE_DOLLAR_STRING;
                objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                index = curFunc->VarInitInfo.AllocVariable(type);
                curFunc->VarInitInfo.StringVars[index] = value;
                break;
            case DslData::ValueData::VALUE_TYPE_STRING:
                type = BRACE_DATA_TYPE_STRING;
                objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                index = curFunc->VarInitInfo.AllocVariable(type);
                curFunc->VarInitInfo.StringVars[index] = value;
                break;
            case DslData::ValueData::VALUE_TYPE_NUM:
                if (value.find('.', 0) != std::string::npos) {
                    double v = StrToDouble(value);
                    if (v >= std::numeric_limits<float>::min() && v <= std::numeric_limits<float>::max()) {
                        type = BRACE_DATA_TYPE_FLOAT;
                        objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                        index = curFunc->VarInitInfo.AllocVariable(type);
                        curFunc->VarInitInfo.NumericVars[index].FloatVal = static_cast<float>(v);
                    }
                    else {
                        type = BRACE_DATA_TYPE_DOUBLE;
                        objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                        index = curFunc->VarInitInfo.AllocVariable(type);
                        curFunc->VarInitInfo.NumericVars[index].DoubleVal = v;
                    }
                }
                else if (value.length() > 0 && value[0] == '-') {
                    int64_t v = StrToInt64(value);
                    if (v >= std::numeric_limits<int32_t>::min()) {
                        type = BRACE_DATA_TYPE_INT32;
                        objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                        index = curFunc->VarInitInfo.AllocVariable(type);
                        curFunc->VarInitInfo.NumericVars[index].Int32Val = static_cast<int32_t>(v);
                    }
                    else if (v >= std::numeric_limits<int64_t>::min()) {
                        type = BRACE_DATA_TYPE_INT64;
                        objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                        index = curFunc->VarInitInfo.AllocVariable(type);
                        curFunc->VarInitInfo.NumericVars[index].Int64Val = v;
                    }
                }
                else {
                    uint64_t v = StrToUInt64(value);
                    if (v <= static_cast<uint64_t>(std::numeric_limits<int32_t>::max())) {
                        type = BRACE_DATA_TYPE_INT32;
                        objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                        index = curFunc->VarInitInfo.AllocVariable(type);
                        curFunc->VarInitInfo.NumericVars[index].Int32Val = static_cast<int32_t>(v);
                    }
                    else if (v <= std::numeric_limits<uint32_t>::max()) {
                        type = BRACE_DATA_TYPE_UINT32;
                        objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                        index = curFunc->VarInitInfo.AllocVariable(type);
                        curFunc->VarInitInfo.NumericVars[index].UInt32Val = static_cast<uint32_t>(v);
                    }
                    else if (v <= static_cast<uint64_t>(std::numeric_limits<int64_t>::max())) {
                        type = BRACE_DATA_TYPE_INT64;
                        objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                        index = curFunc->VarInitInfo.AllocVariable(type);
                        curFunc->VarInitInfo.NumericVars[index].Int64Val = static_cast<int64_t>(v);
                    }
                    else if (v <= std::numeric_limits<uint64_t>::max()) {
                        type = BRACE_DATA_TYPE_UINT64;
                        objTypeId = PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ;
                        index = curFunc->VarInitInfo.AllocVariable(type);
                        curFunc->VarInitInfo.NumericVars[index].UInt64Val = v;
                    }
                }
                break;
            }
            if (type != BRACE_DATA_TYPE_UNKNOWN) {
                if (type == BRACE_DATA_TYPE_OBJECT)
                    curFunc->VarTypeInfos.insert(std::make_pair(key, VarInfo(value, type, PREDEFINED_BRACE_OBJECT_TYPE_NULL, index)));
                else
                    curFunc->VarTypeInfos.insert(std::make_pair(key, VarInfo(value, type, PREDEFINED_BRACE_OBJECT_TYPE_NOTOBJ, index)));
            }
            return index;
        }
        else {
            return it->second.VarIndex;
        }
    }
    BraceApiExecutor BraceCodeStructure::Load(const DslData::ISyntaxComponent& syntaxUnit, OperandLoadtimeInfo& resultInfo)
    {
        BraceApiExecutor tempExecutor;
        if (DoFilterLoad(syntaxUnit, resultInfo, tempExecutor)) {
            return tempExecutor;
        }
        switch (syntaxUnit.GetSyntaxType()) {
        case DslData::ISyntaxComponent::TYPE_VALUE:
            return LoadValue(static_cast<const DslData::ValueData&>(syntaxUnit), resultInfo);
        case DslData::ISyntaxComponent::TYPE_FUNCTION:
            return LoadFunction(static_cast<const DslData::FunctionData&>(syntaxUnit), resultInfo);
        case DslData::ISyntaxComponent::TYPE_STATEMENT:
            return LoadStatement(static_cast<const DslData::StatementData&>(syntaxUnit), resultInfo);
        default:
            return BraceApiExecutor();
        }
    }
    BraceApiExecutor BraceCodeStructure::LoadValue(const DslData::ValueData& data, OperandLoadtimeInfo& resultInfo)
    {
        BraceApiExecutor executor;
        int idType = data.GetIdType();
        if (idType == DslData::ValueData::VALUE_TYPE_IDENTIFIER) {
            const std::string& id = data.GetId();
            auto* p = CreateApi(id);
            if (nullptr != p) {
                //Converts the name to a function without arguments
                auto* fd = new DslData::FunctionData();
                AddSyntaxComponent(fd);
                fd->SetName(data);
                fd->SetParamClass(DslData::FunctionData::PARAM_CLASS_PARENTHESES);
                if (!p->Load(*fd, resultInfo, executor)) {
                    //error
                    std::stringstream ss;
                    ss << "BraceScript error, " << data.GetId() << " line " << data.GetLine();
                    LogError(ss.str());
                }
                return executor;
            }
            else if (id == "break") {
                auto* pBreak = new BreakExp(*this);
                AddApiInstance(pBreak);
                pBreak->Load(data, resultInfo, executor);
                return executor;
            }
            else if (id == "continue") {
                auto* pContinue = new ContinueExp(*this);
                AddApiInstance(pContinue);
                pContinue->Load(data, resultInfo, executor);
                return executor;
            }
            else if (id == "true" || id == "false" || id == "null") {
                auto* pConstGet = new ConstGet(*this);
                AddApiInstance(pConstGet);
                pConstGet->Load(data, resultInfo, executor);
                return executor;
            }
            else if (id.length() > 0 && id[0] == '$') {
                auto* pLocalGet = new LocalVarGet(*this);
                AddApiInstance(pLocalGet);
                pLocalGet->Load(data, resultInfo, executor);
                return executor;
            }
            else if (id.length() > 0 && id[0] == '@') {
                auto* pGlobalGet = new GlobalVarGet(*this);
                AddApiInstance(pGlobalGet);
                pGlobalGet->Load(data, resultInfo, executor);
                return executor;
            }
            else if (!DoLoadValueFailed(data, resultInfo, executor)) {
                //error
                std::stringstream ss;
                ss << "BraceScript error, var must start with '$' or '@', " << data.GetId() << " line " << data.GetLine();
                LogError(ss.str());
            }
            return executor;
        }
        else {
            auto* pConstGet = new ConstGet(*this);
            AddApiInstance(pConstGet);
            pConstGet->Load(data, resultInfo, executor);
            return executor;
        }
    }
    static inline void ConvertMember(DslData::ISyntaxComponent* p, int paramClass)
    {
        if (p->GetSyntaxType() == DslData::ISyntaxComponent::TYPE_VALUE) {
            auto* pvd = static_cast<DslData::ValueData*>(p);
            if (pvd->IsIdentifier() && (paramClass == DslData::FunctionData::PARAM_CLASS_PERIOD
                || paramClass == DslData::FunctionData::PARAM_CLASS_POINTER)) {
                pvd->SetType(DslData::ValueData::VALUE_TYPE_STRING);
            }
        }
    }
    BraceApiExecutor BraceCodeStructure::LoadFunction(const DslData::FunctionData& data, OperandLoadtimeInfo& resultInfo)
    {
        BraceApiExecutor executor;
        if (data.HaveParam()) {
            auto& callData = data;
            if (!callData.HaveId() && !callData.IsHighOrder() && (callData.GetParamClassUnmasked() == DslData::FunctionData::PARAM_CLASS_PARENTHESES || callData.GetParamClassUnmasked() == DslData::FunctionData::PARAM_CLASS_BRACKET)) {
                switch (callData.GetParamClassUnmasked()) {
                case DslData::FunctionData::PARAM_CLASS_PARENTHESES: {
                    int num = callData.GetParamNum();
                    if (num == 1) {
                        auto* param = callData.GetParam(0);
                        return Load(*param, resultInfo);
                    }
                    else {
                        auto* p = CreateApi("tuple");
                        p->Load(data, resultInfo, executor);
                        return executor;
                    }
                }break;
                case DslData::FunctionData::PARAM_CLASS_BRACKET: {
                    auto* p = CreateApi("array");
                    p->Load(data, resultInfo, executor);
                    return executor;
                }break;
                }
            }
            else if (!callData.HaveParam()) {
                //regeneration
                return Load(callData.GetName(), resultInfo);
            }
            else {
                int paramClass = callData.GetParamClassUnmasked();
                auto& op = callData.GetId();
                if (callData.IsOperatorParamClass() && ((op.length() == 1 && op[0] == '=') ||
                    (op.length() == 2 && op[0] == '+' && op[1] == '=') ||
                    (op.length() == 2 && op[0] == '-' && op[1] == '=') ||
                    (op.length() == 2 && op[0] == '*' && op[1] == '=') ||
                    (op.length() == 2 && op[0] == '/' && op[1] == '=') ||
                    (op.length() == 2 && op[0] == '%' && op[1] == '=') ||
                    (op.length() == 2 && op[0] == '&' && op[1] == '=') ||
                    (op.length() == 2 && op[0] == '|' && op[1] == '=') ||
                    (op.length() == 3 && op[0] == '>' && op[1] == '>' && op[2] == '=') ||
                    (op.length() == 3 && op[0] == '<' && op[1] == '<' && op[2] == '='))) {//assignment
                    DslData::FunctionData* pFunc = nullptr;
                    auto* pParam = callData.GetParam(0);
                    if (pParam && pParam->GetSyntaxType() == DslData::ISyntaxComponent::TYPE_FUNCTION) {
                        auto* innerCall = static_cast<DslData::FunctionData*>(pParam);
                        if (nullptr != innerCall) {
                            //obj.property = val -> memberset(obj, property, val)
                            //obj.property += val -> memberset(obj, property, memberget(obj, property) + val)
                            int innerParamClass = innerCall->GetParamClassUnmasked();
                            if (innerParamClass == DslData::FunctionData::PARAM_CLASS_PERIOD ||
                                innerParamClass == DslData::FunctionData::PARAM_CLASS_BRACKET) {
                                auto* newCall = new DslData::FunctionData();
                                AddSyntaxComponent(newCall);
                                if (innerParamClass == DslData::FunctionData::PARAM_CLASS_PERIOD)
                                    newCall->SetName(DslData::ValueData("memberset", DslData::ValueData::VALUE_TYPE_IDENTIFIER));
                                else
                                    newCall->SetName(DslData::ValueData("collectionset", DslData::ValueData::VALUE_TYPE_IDENTIFIER));
                                newCall->SetParamClass(DslData::FunctionData::PARAM_CLASS_PARENTHESES);
                                if (innerCall->IsHighOrder()) {
                                    newCall->AddParamCopyFrom(innerCall->GetLowerOrderFunction());
                                    auto* p = newCall->AddParamCopyFrom(*innerCall->GetParam(0));
                                    ConvertMember(p, innerParamClass);
                                    if (op.length() == 1) {
                                        newCall->AddParamCopyFrom(*callData.GetParam(1));
                                    }
                                    else {
                                        auto* newCalc = newCall->AddFunctionParam();
                                        newCalc->SetName(DslData::ValueData(op.substr(0, op.length() - 1), DslData::ValueData::VALUE_TYPE_IDENTIFIER));

                                        auto* newGet = newCalc->AddFunctionParam();
                                        if (innerParamClass == DslData::FunctionData::PARAM_CLASS_PERIOD)
                                            newGet->SetName(DslData::ValueData("memberget", DslData::ValueData::VALUE_TYPE_IDENTIFIER));
                                        else
                                            newGet->SetName(DslData::ValueData("collectionget", DslData::ValueData::VALUE_TYPE_IDENTIFIER));
                                        newGet->AddParamCopyFrom(innerCall->GetLowerOrderFunction());
                                        newGet->AddParamCopyFrom(*innerCall->GetParam(0));

                                        newCalc->AddParamCopyFrom(*callData.GetParam(1));

                                        newGet->GetName().SetLine(callData.GetLine());
                                        newCalc->GetName().SetLine(callData.GetLine());
                                    }
                                }
                                else {
                                    newCall->AddParamCopyFrom(innerCall->GetName());
                                    auto* p = newCall->AddParamCopyFrom(*innerCall->GetParam(0));
                                    ConvertMember(p, innerParamClass);
                                    if (op.length() == 1) {
                                        newCall->AddParamCopyFrom(*callData.GetParam(1));
                                    }
                                    else {
                                        auto* newCalc = newCall->AddFunctionParam();
                                        newCalc->SetName(DslData::ValueData(op.substr(0, op.length() - 1), DslData::ValueData::VALUE_TYPE_IDENTIFIER));

                                        auto* newGet = newCalc->AddFunctionParam();
                                        if (innerParamClass == DslData::FunctionData::PARAM_CLASS_PERIOD)
                                            newGet->SetName(DslData::ValueData("memberget", DslData::ValueData::VALUE_TYPE_IDENTIFIER));
                                        else
                                            newGet->SetName(DslData::ValueData("collectionget", DslData::ValueData::VALUE_TYPE_IDENTIFIER));
                                        newGet->AddParamCopyFrom(innerCall->GetName());
                                        newGet->AddParamCopyFrom(*innerCall->GetParam(0));

                                        newCalc->AddParamCopyFrom(*callData.GetParam(1));

                                        newGet->GetName().SetLine(callData.GetLine());
                                        newCalc->GetName().SetLine(callData.GetLine());
                                    }
                                }

                                newCall->GetName().SetLine(callData.GetLine());
                                return Load(*newCall, resultInfo);
                            }
                            else if (innerParamClass == DslData::FunctionData::PARAM_CLASS_PARENTHESES && !innerCall->HaveId()) {
                                //(a,b,c) = val;
                                auto* p = CreateApi("tuple_set");
                                p->Load(data, resultInfo, executor);
                                return executor;
                            }
                            else if (op.length() == 1 && innerCall->GetId() == ":" && innerCall->GetParamNum() == 2) {
                                pFunc = innerCall;
                            }
                        }
                    }
                    if (op.length() == 1) {
                        IBraceApi* api0 = nullptr;
                        const std::string& varId = pFunc ? pFunc->GetParamId(0) : callData.GetParamId(0);
                        if (varId.length() > 0 && varId[0] == '$') {
                            api0 = new LocalVarSet(*this);
                            AddApiInstance(api0);
                        }
                        else if (varId.length() > 0 && varId[0] == '@') {
                            api0 = new GlobalVarSet(*this);
                            AddApiInstance(api0);
                        }
                        if (nullptr != api0) {
                            api0->Load(data, resultInfo, executor);
                            return executor;
                        }
                    }
                }
                else if (op == "+" && callData.GetParamNum() == 1) {
                    auto* p = new PositiveExp(*this, false);
                    AddApiInstance(p);
                    p->Load(callData, resultInfo, executor);
                    return executor;
                }
                else if (op == "-" && callData.GetParamNum() == 1) {
                    auto* p = new NegativeExp(*this, false);
                    AddApiInstance(p);
                    p->Load(callData, resultInfo, executor);
                    return executor;
                }
                else if (op == "`") {
                    //Transform
                    int paramNum = callData.GetParamNum();
                    if (paramNum == 2) {
                        DslData::ISyntaxComponent* param0 = callData.GetParam(0);
                        DslData::ISyntaxComponent* param1 = callData.GetParam(1);
                        if (param0->GetSyntaxType() == DslData::ISyntaxComponent::TYPE_VALUE) {
                            auto&& vd = static_cast<DslData::ValueData&>(*param0);
                            if (vd.GetId() == "return") {
                                //return`exp; => return(exp);
                                auto* newCall = new DslData::FunctionData();
                                AddSyntaxComponent(newCall);
                                newCall->SetName(DslData::ValueData("return", DslData::ValueData::VALUE_TYPE_IDENTIFIER));
                                newCall->SetParenthesesParamClass();
                                newCall->AddParamCopyFrom(*param1);

                                newCall->GetName().SetLine(callData.GetLine());
                                return Load(*newCall, resultInfo);
                            }
                            else {
                                //error
                                std::stringstream ss;
                                ss << "BraceScript error, compound statements within an expression cannot be abbreviated to the brace-less form, return statements must be enclosed in parentheses, " << data.GetId() << " line " << data.GetLine();
                                LogError(ss.str());
                                return executor;
                            }
                        }
                        else if (param0->GetSyntaxType() == DslData::ISyntaxComponent::TYPE_FUNCTION) {
                            auto&& fd = static_cast<DslData::FunctionData&>(*param0);
                            if (fd.IsOperatorParamClass() || fd.IsTernaryOperatorParamClass()) {
                                //error
                                std::stringstream ss;
                                ss << "BraceScript error, compound statements within an expression cannot be abbreviated to the brace-less form, return statements must be enclosed in parentheses, " << data.GetId() << " line " << data.GetLine();
                                LogError(ss.str());
                                return executor;
                            }
                            else {
                                //if(cond)`exp; => if(cond){exp;}
                                //while(cond)`exp; => while(cond){exp;}
                                //loop(ct)`exp; => loop(ct){exp;}
                                //looplist(list)`exp; => loop(list){exp;}
                                //foreachvalue(v1,v2,...)`exp; => foreachvalue(v1,v2,...){exp;}
                                auto* newCall = new DslData::FunctionData();
                                AddSyntaxComponent(newCall);
                                newCall->GetName().SetFunctionCopyFrom(fd);
                                newCall->SetStatementParamClass();
                                newCall->AddParamCopyFrom(*param1);

                                newCall->GetName().SetLine(callData.GetLine());
                                return Load(*newCall, resultInfo);
                            }
                        }
                        else {
                            //error
                            std::stringstream ss;
                            ss << "BraceScript error, compound statements within an expression cannot be abbreviated to the brace-less form, return statements must be enclosed in parentheses, " << data.GetId() << " line " << data.GetLine();
                            LogError(ss.str());
                            return executor;
                        }
                    }
                }
                else if (op == "=>") {
                    //lambda expression
                    auto* p = CreateApi("lambda");
                    p->Load(callData, resultInfo, executor);
                    return executor;
                }
                else if (op == ":") {
                    //decl expression
                    if (callData.GetParamNum() == 2) {
                        auto* p1 = callData.GetParam(0);
                        auto* p2 = callData.GetParam(1);
                        if (p1->GetSyntaxType() == DslData::ISyntaxComponent::TYPE_VALUE &&
                            (p2->GetSyntaxType() == DslData::ISyntaxComponent::TYPE_VALUE ||
                                (p2->GetSyntaxType() == DslData::ISyntaxComponent::TYPE_FUNCTION && static_cast<DslData::FunctionData*>(p2)->GetParamClassUnmasked() == DslData::FunctionData::PARAM_CLASS_ANGLE_BRACKET_COLON))) {
                            const std::string& id = p1->GetId();
                            if (id.length() > 0 && id[0] == '$') {
                                auto* pLocalDecl = new LocalVarDecl(*this);
                                AddApiInstance(pLocalDecl);
                                pLocalDecl->Load(data, resultInfo, executor);
                                return executor;
                            }
                            else if (id.length() > 0 && id[0] == '@') {
                                auto* pGlobalDecl = new GlobalVarDecl(*this);
                                AddApiInstance(pGlobalDecl);
                                pGlobalDecl->Load(data, resultInfo, executor);
                                return executor;
                            }
                        }
                    }
                }
                else {
                    if (callData.IsHighOrder()) {
                        auto& innerCall = callData.GetLowerOrderFunction();
                        int innerParamClass = innerCall.GetParamClassUnmasked();
                        if (paramClass == DslData::FunctionData::PARAM_CLASS_PARENTHESES && (
                            innerParamClass == DslData::FunctionData::PARAM_CLASS_PERIOD ||
                            innerParamClass == DslData::FunctionData::PARAM_CLASS_BRACKET)) {
                            //obj.member(a,b,...) or obj[member](a,b,...) -> membercall(obj,member,a,b,...)
                            std::string apiName;
                            std::string member = innerCall.GetParamId(0);
                            if (GetLinqMethods().find(member) != GetLinqMethods().end()) {
                                apiName = "linq";
                            }
                            else if (innerParamClass == DslData::FunctionData::PARAM_CLASS_PERIOD) {
                                apiName = "membercall";
                            }
                            else {
                                apiName = "collectioncall";
                            }
                            auto* newCall = new DslData::FunctionData();
                            AddSyntaxComponent(newCall);
                            newCall->SetName(DslData::ValueData(apiName, DslData::ValueData::VALUE_TYPE_IDENTIFIER));
                            newCall->SetParamClass(DslData::FunctionData::PARAM_CLASS_PARENTHESES);
                            if (innerCall.IsHighOrder()) {
                                newCall->AddParamCopyFrom(innerCall.GetLowerOrderFunction());
                                auto* p = newCall->AddParamCopyFrom(*innerCall.GetParam(0));
                                ConvertMember(p, innerParamClass);
                                for (int i = 0; i < callData.GetParamNum(); ++i) {
                                    newCall->AddParamCopyFrom(*callData.GetParam(i));
                                }
                            }
                            else {
                                newCall->AddParamCopyFrom(innerCall.GetName());
                                auto* p = newCall->AddParamCopyFrom(*innerCall.GetParam(0));
                                ConvertMember(p, innerParamClass);
                                for (int i = 0; i < callData.GetParamNum(); ++i) {
                                    newCall->AddParamCopyFrom(*callData.GetParam(i));
                                }
                            }

                            newCall->GetName().SetLine(callData.GetLine());
                            return Load(*newCall, resultInfo);
                        }
                    }
                    if (paramClass == DslData::FunctionData::PARAM_CLASS_PERIOD ||
                        paramClass == DslData::FunctionData::PARAM_CLASS_BRACKET) {
                        //obj.property or obj[property] -> memberget(obj,property)
                        auto* newCall = new DslData::FunctionData();
                        AddSyntaxComponent(newCall);
                        if (paramClass == DslData::FunctionData::PARAM_CLASS_PERIOD)
                            newCall->SetName(DslData::ValueData("memberget", DslData::ValueData::VALUE_TYPE_IDENTIFIER));
                        else
                            newCall->SetName(DslData::ValueData("collectionget", DslData::ValueData::VALUE_TYPE_IDENTIFIER));
                        newCall->SetParamClass(DslData::FunctionData::PARAM_CLASS_PARENTHESES);
                        if (callData.IsHighOrder()) {
                            newCall->AddParamCopyFrom(callData.GetLowerOrderFunction());
                            [[maybe_unused]] auto* p = newCall->AddParamCopyFrom(*callData.GetParam(0));
                            ConvertMember(callData.GetParam(0), callData.GetParamClassUnmasked());
                        }
                        else {
                            newCall->AddParamCopyFrom(callData.GetName());
                            [[maybe_unused]] auto* p = newCall->AddParamCopyFrom(*callData.GetParam(0));
                            ConvertMember(callData.GetParam(0), callData.GetParamClassUnmasked());
                        }

                        newCall->GetName().SetLine(callData.GetLine());
                        return Load(*newCall, resultInfo);
                    }
                }
            }
        }
        else {
            if (data.HaveStatement()) {
                if (!data.HaveId() && !data.IsHighOrder()) {
                    auto* p = CreateApi("hashtable");
                    p->Load(data, resultInfo, executor);
                    return executor;
                }
            }
            else if (!data.HaveExternScript()) {
                //degeneration
                return Load(data.GetName(), resultInfo);
            }
        }
        IBraceApi* api = nullptr;
        const std::string& name = data.GetId();
        if (m_Funcs.find(name) != m_Funcs.end()) {
            api = new FunctionExecutor(*this);
            AddApiInstance(api);
        }
        else {
            api = CreateApi(name);
        }
        if (nullptr != api) {
            if (!api->Load(data, resultInfo, executor)) {
                //error
                std::stringstream ss;
                ss << "BraceScript error, " << data.GetId() << " line " << data.GetLine();
                LogError(ss.str());
            }
        }
        else {
            if (!DoLoadFunctionFailed(data, resultInfo, executor)) {
                //error
                std::stringstream ss;
                ss << "BraceScript error, " << data.GetId() << " line " << data.GetLine();
                LogError(ss.str());
            }
        }
        return executor;
    }
    BraceApiExecutor BraceCodeStructure::LoadStatement(const DslData::StatementData& data, OperandLoadtimeInfo& resultInfo)
    {
        BraceApiExecutor executor;
        IBraceApi* ret = CreateApi(data.GetId());
        if (nullptr != ret) {
            auto* first = data.GetFirst()->AsValue();
            if (nullptr != first) {
                //convert command line to function call
                auto* fd = new DslData::FunctionData();
                AddSyntaxComponent(fd);
                fd->SetName(*first);
                for (int argi = 1; argi < data.GetFunctionNum(); ++argi) {
                    auto* pfd = data.GetFunction(argi);
                    if (nullptr != pfd) {
                        fd->AddParamCopyFrom(*pfd);
                    }
                }
                if (!ret->Load(*fd, resultInfo, executor)) {
                    //error
                    std::stringstream ss;
                    ss << "BraceScript error, " << data.GetId() << " line " << data.GetLine();
                    LogError(ss.str());
                }
                return executor;
            }
            if (!ret->Load(data, resultInfo, executor)) {
                //error
                std::stringstream ss;
                ss << "BraceScript error, " << data.GetId() << " line " << data.GetLine();
                LogError(ss.str());
            }
        }
        else if (!DoLoadStatementFailed(data, resultInfo, executor)) {
            //error
            std::stringstream ss;
            ss << "BraceScript error, " << data.GetId() << " line " << data.GetLine();
            LogError(ss.str());
        }
        return executor;
    }

    bool BraceCodeStructure::DoFilterLoad(const DslData::ISyntaxComponent& syntaxUnit, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor)
    {
        if (OnFilterLoad)
            return OnFilterLoad(syntaxUnit, resultInfo, executor);
        return false;
    }
    bool BraceCodeStructure::DoLoadValueFailed(const DslData::ValueData& data, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor)
    {
        if (OnLoadValueFailed)
            return OnLoadValueFailed(data, resultInfo, executor);
        return false;
    }
    bool BraceCodeStructure::DoLoadFunctionFailed(const DslData::FunctionData& data, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor)
    {
        if (OnLoadFunctionFailed)
            return OnLoadFunctionFailed(data, resultInfo, executor);
        return false;
    }
    bool BraceCodeStructure::DoLoadStatementFailed(const DslData::StatementData& data, OperandLoadtimeInfo& resultInfo, BraceApiExecutor& executor)
    {
        if (OnLoadStatementFailed)
            return OnLoadStatementFailed(data, resultInfo, executor);
        return false;
    }

    void BraceCodeStructure::RegisterInnerApis()
    {
        RegisterApi("+", "add operator", new BraceApiFactoryWithArgs<AddExp, bool>(false));
        RegisterApi("-", "sub operator", new BraceApiFactoryWithArgs<SubExp, bool>(false));
        RegisterApi("*", "mul operator", new BraceApiFactoryWithArgs<MulExp, bool>(false));
        RegisterApi("/", "div operator", new BraceApiFactoryWithArgs<DivExp, bool>(false));
        RegisterApi("%", "mod operator", new BraceApiFactoryWithArgs<ModExp, bool>(false));
        RegisterApi("&", "bitand operator", new BraceApiFactoryWithArgs<BitAndExp, bool>(false));
        RegisterApi("|", "bitor operator", new BraceApiFactoryWithArgs<BitOrExp, bool>(false));
        RegisterApi("^", "bitxor operator", new BraceApiFactoryWithArgs<BitXorExp, bool>(false));
        RegisterApi("~", "bitnot operator", new BraceApiFactoryWithArgs<BitNotExp, bool>(false));
        RegisterApi("<<", "left shift operator", new BraceApiFactoryWithArgs<LShiftExp, bool>(false));
        RegisterApi(">>", "right shift operator", new BraceApiFactoryWithArgs<RShiftExp, bool>(false));

        RegisterApi("+=", "compound add assignment", new BraceApiFactoryWithArgs<AddExp, bool>(true));
        RegisterApi("-=", "compound sub assignment", new BraceApiFactoryWithArgs<SubExp, bool>(true));
        RegisterApi("*=", "compound mul assignment", new BraceApiFactoryWithArgs<MulExp, bool>(true));
        RegisterApi("/=", "compound div assignment", new BraceApiFactoryWithArgs<DivExp, bool>(true));
        RegisterApi("%=", "compound mod assignment", new BraceApiFactoryWithArgs<ModExp, bool>(true));
        RegisterApi("&=", "compound bitand assignment", new BraceApiFactoryWithArgs<BitAndExp, bool>(true));
        RegisterApi("|=", "compound bitor assignment", new BraceApiFactoryWithArgs<BitOrExp, bool>(true));
        RegisterApi("^=", "compound bitxor assignment", new BraceApiFactoryWithArgs<BitXorExp, bool>(true));
        RegisterApi("<<=", "compound left shift assignment", new BraceApiFactoryWithArgs<LShiftExp, bool>(true));
        RegisterApi(">>=", "compound right shift assignment", new BraceApiFactoryWithArgs<RShiftExp, bool>(true));

        RegisterApi("++", "increment assignment", new BraceApiFactoryWithArgs<IncExp, bool>(true));
        RegisterApi("--", "decrement assignment", new BraceApiFactoryWithArgs<DecExp, bool>(true));

        RegisterApi(">", "great operator", new BraceApiFactoryWithArgs<GreatExp, bool>(false));
        RegisterApi(">=", "great equal opeartor", new BraceApiFactoryWithArgs<GreatEqualExp, bool>(false));
        RegisterApi("<", "less operator", new BraceApiFactoryWithArgs<LessExp, bool>(false));
        RegisterApi("<=", "less equal operator", new BraceApiFactoryWithArgs<LessEqualExp, bool>(false));
        RegisterApi("==", "equal operator", new BraceApiFactoryWithArgs<EqualExp, bool>(false));
        RegisterApi("!=", "not equal operator", new BraceApiFactoryWithArgs<NotEqualExp, bool>(false));
        RegisterApi("&&", "logical and operator", new BraceApiFactoryWithArgs<AndExp, bool>(false));
        RegisterApi("||", "logical or operator", new BraceApiFactoryWithArgs<OrExp, bool>(false));
        RegisterApi("!", "logical not operator", new BraceApiFactoryWithArgs<NotExp, bool>(false));
        RegisterApi("?", "conditional expression", new BraceApiFactory<CondExp>());
        RegisterApi("echo", "echo(arg,...) function", new BraceApiFactory<EchoExp>());
        RegisterApi("if", "if(cond)func(args); or if(cond){...}[elif/elseif(cond){...}else{...}]; statement", new BraceApiFactory<IfExp>());
        RegisterApi("try", "try{...}[catch[(err)]{...}][finally{...}]; at least one catch/finally clause is required", new BraceApiFactory<TryExp>());
        RegisterApi("while", "while(cond)func(args); or while(cond){...}; statement, iterator is $$", new BraceApiFactory<WhileExp>());
        RegisterApi("loop", "loop(ct)func(args); or loop(ct){...}; statement, iterator is $$", new BraceApiFactory<LoopExp>());
        RegisterApi("for_each_value", "for_each_value(args)func(args); or for_each_value(args){...}; statement, iterator is $$", new BraceApiFactory<ForEachValueExp>());
        RegisterApi("return", "return(exp); or return <- exp; or return val; statement", new BraceApiFactory<ReturnExp>());
        RegisterApi("throw", "throw([message:string]); raise a script error", new BraceApiFactory<ThrowExp>());
        RegisterApi("func", "func(name){...}; or func(name)params($a:int32,$b:int8,...)int{...}; or func(name)params($a:int32,$b:int8,...){...}; define function", new BraceApiFactory<FunctionDefine>());

        /// Because we didn't implement Object internally, we kept these apis, but we had to implement them externally
        /// -----------------------------------------------------------------------------------------------------------
        /// RegisterApi("member_call", "member_call api", new BraceApiFactory<MemberCallExp>());
        /// RegisterApi("member_set", "member_set api", new BraceApiFactory<MemberSetExp>());
        /// RegisterApi("member_get", "member_get api", new BraceApiFactory<MemberGetExp>());
        /// RegisterApi("collection_call", "collection_call api", new BraceApiFactory<CollectionCallExp>());
        /// RegisterApi("collection_set", "collection_set api", new BraceApiFactory<CollectionSetExp>());
        /// RegisterApi("collection_get", "collection_get api", new BraceApiFactory<CollectionGetExp>());
        /// RegisterApi("linq", "linq statement", new BraceApiFactory<LinqExp>());
        /// RegisterApi("lambda", "lamdba expression", new BraceApiFactory<LambdaExp>());
        /// RegisterApi("tuple", "(v1,v2,...) or tuple(v1,v2,...) object", new BraceApiFactory<TupleExp>());
        /// RegisterApi("tuple_set", "(var1,var2,...) = (v1,v2,...) or tuple_set((var1,var2,...), (v1,v2,...))", new BraceApiFactory<TupleSetExp>());
        /// RegisterApi("array", "array object", new BraceApiFactory<ArrayExp>());
        /// RegisterApi("hashtable", "hashtable object", new BraceApiFactory<HashtableExp>());
        /// RegisterApi("loop_list", "loop_list statement", new BraceApiFactory<LoopListExp>());
        /// ----------------------------------------------------------------------------------------------------------
    }
    void BraceCodeStructure::Init()
    {
        m_HasWarn = false;
        m_HasError = false;
        m_NextUniqueId = 0;
        m_LastBlockId = 0;

        std::string name = "global";
        auto pair = m_Funcs.insert(std::make_pair(name, FuncInfo()));
        auto* p = &(pair.first->second);
        m_GlobalFunc = p;
        p->Name = name;
    }
    void BraceCodeStructure::Release()
    {
        m_LexicalScopeStack.clear();
        m_FuncInfoStack = FuncInfoStack();

        m_GlobalFunc = nullptr;

        m_Funcs.clear();
        for (auto* p : m_ApiInstances) {
            delete p;
        }
        m_ApiInstances.clear();
        for (auto* p : m_AddedSyntaxComponents) {
            delete p;
        }
        m_AddedSyntaxComponents.clear();
        m_FuncApiTypeInfos.clear();
    }
    bool BraceCodeStructure::DoLoadTypeInfo(const DslData::ISyntaxComponent& syntaxComp, OperandLoadtimeInfo& loadInfo)
    {
        Load(syntaxComp, loadInfo);
        if (loadInfo.Type != Brace::BRACE_DATA_TYPE_UNKNOWN && loadInfo.ObjectTypeId != Brace::PREDEFINED_BRACE_OBJECT_TYPE_UNKNOWN)
            return true;
        return false;
    }
    const RuntimeStack& BraceRuntime::GetRuntimeStack()const
    {
        RuntimeStack* p = nullptr;
        if (m_OnGetRuntimeStack) {
            p = m_OnGetRuntimeStack();
        }
        if (nullptr != p)
            return *p;
        else
            return m_RuntimeStack;
    }
    RuntimeStack& BraceRuntime::GetRuntimeStack()
    {
        RuntimeStack* p = nullptr;
        if (m_OnGetRuntimeStack) {
            p = m_OnGetRuntimeStack();
        }
        if (nullptr != p)
            return *p;
        else
            return m_RuntimeStack;
    }

    BraceScript::BraceScript() :OnInfo(nullptr), OnWarn(nullptr), OnError(nullptr), OnGetObjectTypeId(nullptr), OnGetObjectTypeName(nullptr), OnObjectAssignCheck(nullptr), OnFilterLoad(nullptr), OnLoadValueFailed(nullptr), OnLoadFunctionFailed(nullptr), OnLoadStatementFailed(nullptr), OnGetRuntimeStack(nullptr)
    {
        m_CodeStructure = std::make_shared<BraceCodeStructure>();
        m_Runtime = std::make_shared<BraceRuntime>(m_CodeStructure, OnGetRuntimeStack);
        SyncCallbacks();
    }
    BraceScript::~BraceScript()
    {
    }
    void BraceScript::SyncCallbacks()
    {
        m_CodeStructure->OnInfo = OnInfo;
        m_CodeStructure->OnWarn = OnWarn;
        m_CodeStructure->OnError = OnError;
        m_CodeStructure->OnGetObjectTypeId = OnGetObjectTypeId;
        m_CodeStructure->OnGetObjectTypeName = OnGetObjectTypeName;
        m_CodeStructure->OnObjectAssignCheck = OnObjectAssignCheck;
        m_CodeStructure->OnFilterLoad = OnFilterLoad;
        m_CodeStructure->OnLoadValueFailed = OnLoadValueFailed;
        m_CodeStructure->OnLoadFunctionFailed = OnLoadFunctionFailed;
        m_CodeStructure->OnLoadStatementFailed = OnLoadStatementFailed;
        m_Runtime->SetRuntimeStackDelegation(OnGetRuntimeStack);
    }
    std::shared_ptr<BraceRuntime> BraceScript::GetRuntime()const
    {
        m_Runtime->SetRuntimeStackDelegation(OnGetRuntimeStack);
        return m_Runtime;
    }
    const std::unordered_set<std::string>& BraceScript::GetLinqMethods()const
    {
        return m_CodeStructure->GetApiRegistry()->GetLinqMethods();
    }
    std::unordered_set<std::string>& BraceScript::GetLinqMethods()
    {
        return m_CodeStructure->GetApiRegistry()->GetLinqMethods();
    }
    void BraceScript::RegisterApi(const std::string& id, const std::string& doc, IBraceApiFactory* pApiFactory)
    {
        m_CodeStructure->GetApiRegistry()->RegisterApi(id, doc, pApiFactory);
    }
    void BraceScript::RegisterApi(std::string&& id, std::string&& doc, IBraceApiFactory* pApiFactory)
    {
        m_CodeStructure->GetApiRegistry()->RegisterApi(std::move(id), std::move(doc), pApiFactory);
    }
    const std::map<std::string, std::string>& BraceScript::GetApiDocs()const
    {
        return m_CodeStructure->GetApiRegistry()->GetApiDocs();
    }
    void BraceScript::LoadFuncApiTypeInfo(const DslData::DslFile& dslInfos)
    {
        SyncCallbacks();
        m_CodeStructure->LoadFuncApiTypeInfo(dslInfos);
    }
    void BraceScript::AddFuncApiTypeInfo(const std::string& name, const FuncApiTypeInfo& info)
    {
        m_CodeStructure->AddFuncApiTypeInfo(name, info);
    }
    void BraceScript::AddFuncApiTypeInfo(std::string&& name, FuncApiTypeInfo&& info)
    {
        m_CodeStructure->AddFuncApiTypeInfo(std::move(name), std::move(info));
    }
    FuncInfo* BraceScript::GetOrAddFuncInfo(const std::string& name)
    {
        return m_CodeStructure->GetOrAddFuncInfo(name);
    }
    void BraceScript::AddSyntaxComponent(DslData::ISyntaxComponent* p)
    {
        m_CodeStructure->AddSyntaxComponent(p);
    }
    void BraceScript::AddApiInstance(IBraceApi* p)
    {
        m_CodeStructure->AddApiInstance(p);
    }
    IBraceApi* BraceScript::CreateApi(const std::string& name)
    {
        return m_CodeStructure->CreateApi(name);
    }
    BraceRuntime::BraceRuntime(std::shared_ptr<BraceCodeStructure> codeStructure, GetRuntimeStackDelegation onGetRuntimeStack) :m_CodeStructure(std::move(codeStructure)), m_OnGetRuntimeStack(std::move(onGetRuntimeStack)), m_GlobalVariables(nullptr), m_ForceQuit(false), m_HasScriptError(false), m_ScriptError(), m_HasCurrentScriptError(false), m_CurrentScriptError()
    {
        SyncGlobalVariables();
    }
    BraceRuntime::~BraceRuntime()
    {
        delete m_GlobalVariables;
    }
    void BraceRuntime::Reset()
    {
        auto& activeStack = GetRuntimeStack();
        while (!activeStack.empty()) {
            activeStack.pop();
        }
        while (!m_RuntimeStack.empty()) {
            m_RuntimeStack.pop();
        }
        m_FramePools.clear();
        m_ForceQuit = false;
        ClearScriptError();
        ClearCurrentScriptError();
        if (nullptr != m_GlobalVariables) {
            delete m_GlobalVariables;
            m_GlobalVariables = nullptr;
        }
        SyncGlobalVariables();
    }
    void BraceRuntime::SyncGlobalVariables()
    {
        auto* globalFunc = m_CodeStructure->GlobalFuncInfo();
        if (nullptr == globalFunc)
            return;
        const auto& init = globalFunc->VarInitInfo;
        if (nullptr == m_GlobalVariables) {
            m_GlobalVariables = new VariableInfo(init);
            return;
        }
        auto& vars = *m_GlobalVariables;
        int oldNumeric = static_cast<int>(vars.NumericVars.size());
        int oldString = static_cast<int>(vars.StringVars.size());
        int oldObject = static_cast<int>(vars.ObjectVars.size());
        int oldRef = static_cast<int>(vars.ReferenceVars.size());
        vars.NumericVars.resize(init.NumericVars.size());
        vars.StringVars.resize(init.StringVars.size());
        vars.ObjectVars.resize(init.ObjectVars.size());
        vars.ReferenceVars.resize(init.ReferenceVars.size());
        for (int i = oldNumeric; i < static_cast<int>(init.NumericVars.size()); ++i) vars.NumericVars[i] = init.NumericVars[i];
        for (int i = oldString; i < static_cast<int>(init.StringVars.size()); ++i) vars.StringVars[i] = init.StringVars[i];
        for (int i = oldObject; i < static_cast<int>(init.ObjectVars.size()); ++i) vars.ObjectVars[i] = init.ObjectVars[i];
        for (int i = oldRef; i < static_cast<int>(init.ReferenceVars.size()); ++i) vars.ReferenceVars[i] = init.ReferenceVars[i];
    }
    BraceApiRegistry::BraceApiRegistry()
    {
        m_LinqMethods = {
            "where", "filter", "select", "map", "orderby", "orderbydesc", "top", "take", "skip",
            "distinct", "groupby", "concat", "any", "all", "count", "first", "last",
            "aggregate", "reduce", "sum", "min", "max", "average"
        };
    }
    bool BraceApiRegistry::TryMarkInnerApisRegistered()
    {
        if (m_InnerApisRegistered)
            return false;
        m_InnerApisRegistered = true;
        return true;
    }
    BraceApiRegistry::~BraceApiRegistry()
    {
        for (auto&& pair : m_ApiFactories) {
            delete pair.second;
        }
    }
    const std::unordered_set<std::string>& BraceApiRegistry::GetLinqMethods()const
    {
        return m_LinqMethods;
    }
    std::unordered_set<std::string>& BraceApiRegistry::GetLinqMethods()
    {
        return m_LinqMethods;
    }
    void BraceApiRegistry::RegisterApi(const std::string& id, const std::string& doc, IBraceApiFactory* pApiFactory)
    {
        std::string str = id;
        std::string strDoc = doc;
        RegisterApi(std::move(str), std::move(strDoc), pApiFactory);
    }
    IBraceApiFactory* BraceApiRegistry::FindApiFactory(const std::string& name)const
    {
        auto it = m_ApiFactories.find(name);
        return it != m_ApiFactories.end() ? it->second : nullptr;
    }
    void BraceApiRegistry::RegisterApi(std::string&& id, std::string&& doc, IBraceApiFactory* pApiFactory)
    {
        auto docIt = m_ApiDocs.find(id);
        if (docIt == m_ApiDocs.end()) {
            m_ApiDocs.insert(std::make_pair(id, std::move(doc)));
        }
        else {
            docIt->second = std::move(doc);
        }
        auto it = m_ApiFactories.find(id);
        if (it == m_ApiFactories.end()) {
            m_ApiFactories.insert(std::make_pair(std::move(id), pApiFactory));
        }
    }
    const std::map<std::string, std::string>& BraceApiRegistry::GetApiDocs()const
    {
        return m_ApiDocs;
    }
    void BraceScript::SetFailbackApi(AbstractBraceApi* pFailbackApi)
    {
        m_CodeStructure->SetFailbackApi(pFailbackApi);
    }
    AbstractBraceApi* BraceScript::GetFailbackApi()const
    {
        return m_CodeStructure->GetFailbackApi();
    }
    void BraceScript::SetContextObject(const std::shared_ptr<void>& pContext)
    {
        m_CodeStructure->SetContextObject(pContext);
    }
    const std::shared_ptr<void>& BraceScript::GetContextObject()const
    {
        return m_CodeStructure->GetContextObject();
    }
    void BraceScript::Reset()
    {
        auto registry = m_CodeStructure->GetApiRegistry();
        auto* failbackApi = m_CodeStructure->GetFailbackApi();
        auto context = m_CodeStructure->GetContextObject();
        m_CodeStructure = std::make_shared<BraceCodeStructure>(std::move(registry));
        m_Runtime = std::make_shared<BraceRuntime>(m_CodeStructure, OnGetRuntimeStack);
        m_CodeStructure->SetFailbackApi(failbackApi);
        m_CodeStructure->SetContextObject(context);
        SyncCallbacks();
    }
    void BraceCodeStructure::LoadFuncApiTypeInfo(const DslData::DslFile& dslInfos)
    {
        for (int ix = 0; ix < dslInfos.GetDslInfoNum(); ++ix) {
            auto* p = dslInfos.GetDslInfo(ix);
            if (nullptr != p && p->GetSyntaxType() == DslData::ISyntaxComponent::TYPE_STATEMENT && p->GetId() == "func") {
                //func(name)params(paramname : type, ...)rettype;
                std::string id{};
                FuncApiTypeInfo tinfo{};
                auto* pStatement = static_cast<DslData::StatementData*>(p);
                if (pStatement->GetFunctionNum() == 3) {
                    auto pinfo = ParseParamTypeInfo(*pStatement->GetThird());
                    tinfo.RetValue.Type = pinfo.Type;
                    tinfo.RetValue.ObjectTypeId = pinfo.ObjectTypeId;
                }
                if (pStatement->GetFunctionNum() >= 2) {
                    auto* first = pStatement->GetFirst()->AsFunction();
                    if (nullptr != first) {
                        id = first->GetParamId(0);
                    }
                    auto* second = pStatement->GetSecond()->AsFunction();
                    if (nullptr != second) {
                        for (int ix2 = 0; ix2 < second->GetParamNum(); ++ix2) {
                            auto* pParam = second->GetParam(ix2);
                            if (pParam->GetSyntaxType() == DslData::ISyntaxComponent::TYPE_FUNCTION){
                                if (pParam->GetId() == ":") {
                                    auto* pParamFunc = static_cast<DslData::FunctionData*>(pParam);
                                    auto* pTypeDesc = pParamFunc->GetParam(1);
                                    ParamTypeInfo ptinfo = ParseParamTypeInfo(*pTypeDesc);
                                    tinfo.Params.push_back(std::move(ptinfo));
                                }
                                else {
                                    ParamTypeInfo ptinfo = ParseParamTypeInfo(*pParam);
                                    tinfo.Params.push_back(std::move(ptinfo));
                                }
                            }
                            else if (pParam->GetSyntaxType() == DslData::ISyntaxComponent::TYPE_VALUE) {
                                ParamTypeInfo ptinfo = ParseParamTypeInfo(*pParam);
                                tinfo.Params.push_back(std::move(ptinfo));
                            }
                        }
                    }
                }
                AddFuncApiTypeInfo(std::move(id), std::move(tinfo));
            }
        }
    }
    void BraceCodeStructure::AddFuncApiTypeInfo(const std::string& name, const FuncApiTypeInfo& info)
    {
        std::string cname = name;
        FuncApiTypeInfo cinfo = info;
        AddFuncApiTypeInfo(std::move(cname), std::move(cinfo));
    }
    void BraceCodeStructure::AddFuncApiTypeInfo(std::string&& name, FuncApiTypeInfo&& info)
    {
        auto it = m_FuncApiTypeInfos.find(name);
        if (it == m_FuncApiTypeInfos.end()) {
            m_FuncApiTypeInfos.insert(std::make_pair(std::move(name), std::move(info)));
        }
    }
    FuncInfo* BraceCodeStructure::GetOrAddFuncInfo(const std::string& name)
    {
        FuncInfo* p;
        auto it = m_Funcs.find(name);
        if (it == m_Funcs.end()) {
            auto pair = m_Funcs.insert(std::make_pair(name, FuncInfo()));
            p = &(pair.first->second);
            p->Name = name;
        }
        else {
            p = &(it->second);
        }
        return p;
    }
    void BraceCodeStructure::LoadScript(const DslData::DslFile& file)
    {
        for (int ix = 0; ix < file.GetDslInfoNum(); ++ix) {
            auto* p = file.GetDslInfo(ix);
            OperandLoadtimeInfo resultInfo;
            auto executor = Load(*p, resultInfo);
            if (!executor.isNull()) {
                GlobalFuncInfo()->Codes.push_back(std::move(executor));
            }
        }
    }
    void BraceScript::LoadScript(const DslData::DslFile& file)
    {
        SyncCallbacks();
        m_CodeStructure->LoadScript(file);
    }
    void BraceScript::Run()
    {
        Run(0);
    }
    void BraceScript::Run(int start)
    {
        SyncCallbacks();
        m_Runtime->SyncGlobalVariables();
        auto* globalFunc = m_CodeStructure->GlobalFuncInfo();
        auto* globalVariables = m_Runtime->GlobalVariables();
        if (nullptr == globalFunc || start < 0)
            return;
        auto* curFunc = globalFunc;
        auto& codes = curFunc->Codes;
        int num = static_cast<int>(codes.size());
        for (int ix = start; ix < num; ++ix) {
            auto& p = codes[ix];
            int r = p(*m_Runtime, *globalVariables, *globalVariables);
            if (m_Runtime->IsForceQuit())
                break;
            switch (r) {
            case BRACE_FLOW_CONTROL_RETURN:
                r = BRACE_FLOW_CONTROL_NORMAL;
                break;
            case BRACE_FLOW_CONTROL_EXCEPTION:
                if (OnError)
                    OnError("BraceScript error: " + m_Runtime->GetScriptError());
                m_Runtime->ClearScriptError();
                return;
            case BRACE_FLOW_CONTROL_EFFECT:
                break;
            }
        }
        /// for REPL, global vars aren't free here, call Reset or Destructor to free explicitly
        /*
        for (auto&& sptr : m_GlobalVariables->ObjectVars) {
            sptr = nullptr;
        }
        */
    }
    int BraceScript::GetGlobalCodeNum()const
    {
        return m_CodeStructure->GetGlobalCodeNum();
    }

    void TranslateBraceDslError(std::string& err)
    {
        if (err.find("OP_TOKEN_0") != std::string::npos) {
            std::stringstream ss;
            ss << "BraceScript error, compound statements within an expression cannot be abbreviated to the brace-less form, return statements must be enclosed in parentheses (" << err << ")";
            err = ss.str();
        }
    }
}