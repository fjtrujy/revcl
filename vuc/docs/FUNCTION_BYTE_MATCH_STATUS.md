# VUC 2004.1 — original-function byte-match inventory

Generated from the canonical VUC ELF symbol inventory, accepted exact
function manifests, and successful historical GCC 3.3.3
relocation/literal-verified partial-checkpoint runs for both compiler
configurations, plus independently verified experimental instruction regions.
Promoted identities are counted once; selected partials
use the strongest protected checkpoint.

**Current whole-ELF status: 100% (314,338/314,338 bytes).** Commit `6f841c01`
(December 12, 2026) closes all remaining functions and the entire executable.
The original SHA-256 is `14c77997057f279ab25a3591c6a379d6e4744f2b1551271d43602948c037d8cf`.
See the [current reproduction procedure](../../docs/VUC_REPRODUCIBLE_BUILD.md).

The following totals preserve the older independently authenticated *isolated
function-manifest* checkpoint, not the current executable completion status.

## Historical checkpoint totals

- Named text symbols: **298**.
- **285** exact functions (95.64% of named symbols), **94,509** verified exact instruction bytes.
- **6** independently verified runtime functions with zero ELF st_size, **234** recovered instruction bytes.
- **291** total byte-exact bodies (97.65% of named symbols), **94,743** instruction bytes including runtime.
- Source-reconstructed exact functions occupy **94,509/163,475** original bytes across all known named function extents (**57.8%**). This is a *strict accepted-function extent ratio*, NOT whole-ELF byte matching.
- **7** selected experimental functions, **2** eligible original-length partials matching **4,055/13,164** bytes
  within those partial functions only.
- **5** size-independent region experiments matching **8,875/55,568** original instruction bytes.
  Region scores exclude unverified dispatch instructions and do not count as strict partials.
- **0** unresolved symbols; all six zero-sized ELF symbols have recovered extents.
- Historical isolated-function checkpoint only; superseded by the full ELF gate.

## Strict partial checkpoints (sorted by missing instruction bytes)

| Original address | Function | Original size | Verified bytes | Missing bytes |
| --- | --- | ---: | ---: | ---: |
| 0x080687a0 | `Check(ASTLValExpr*)` | 5174 | 203/5174 | 4971 |
| 0x08052200 | `Assemble(IR::Register const&, IR::Expr_Data*, InstructionList&)` | 7990 | 3852/7990 | 4138 |

## Size-independent experimental instruction regions

Only complete instructions at identical original offsets are counted, after relocation
authentication. Candidate extent may differ. These scores are not exact acceptance,
strict partial credit, semantic equivalence, or a whole-ELF score.

| Original address | Function | Original size | Candidate size | Verified region bytes |
| --- | --- | ---: | ---: | ---: |
| 0x0804d7c0 | `AddFloat4Members(SymbolTable&)` | 4538 | 4789 | 346/4538 |
| 0x08058640 | `AssembleBinOpInt(IR::Register const&, IR::Expr_Data*, InstructionList&)` | 7588 | 7585 | 194/7588 |
| 0x08056210 | `AssembleBinOpFloat4(IR::Register const&, IR::Expr_Data*, InstructionList&)` | 9258 | 9253 | 359/9258 |
| 0x0805cd30 | `script_parse()` | 14922 | 14922 | 5259/14922 |
| 0x08063c60 | `Check(ASTExpr*)` | 19262 | 18520 | 2717/19262 |

## Unresolved function symbols

| Original address | Function | Original size | Verified bytes |
| --- | --- | ---: | ---: |

## Independently recovered runtime functions

Raw ELF st_size remains zero. Recovered extents end at actual terminal instructions;
inter-function alignment is excluded. Verification uses pinned Debian CRT objects
and the compiler-generated PIC thunk. See [runtime recovery](2026-11-26-runtime-recovery.md).

| Original address | Function | Recovered extent | Verified bytes |
| --- | --- | ---: | ---: |
| 0x08049a20 | `_start` | 34 | 34/34 |
| 0x08049a44 | `call_gmon_start` | 34 | 34/34 |
| 0x08049a70 | `__do_global_dtors_aux` | 62 | 62/62 |
| 0x08049ab0 | `frame_dummy` | 52 | 52/52 |
| 0x08072020 | `__i686.get_pc_thunk.bx` | 4 | 4/4 |
| 0x08072030 | `__do_global_ctors_aux` | 48 | 48/48 |

## Accepted byte-exact function symbols

| Original address | Function | Original size | Verified bytes |
| --- | --- | ---: | ---: |
| 0x08049af0 | `__static_initialization_and_destruction_0(int, int)` | 66 | 66/66 |
| 0x08049b40 | `AsmOutput_WritePrologue(std::basic_ofstream<char, std::char_traits<char> >&)` | 30 | 30/30 |
| 0x08049b60 | `AsmOutput_WriteEpilogue(std::basic_ofstream<char, std::char_traits<char> >&)` | 30 | 30/30 |
| 0x08049b80 | `AlignString(char const*, int)` | 145 | 145/145 |
| 0x08049c20 | `AlignConstant(char const*)` | 69 | 69/69 |
| 0x08049c70 | `AsmOutput_PrintInstruction(Instruction*, std::basic_ofstream<char, std::char_traits<char> >&)` | 382 | 382/382 |
| 0x08049df0 | `AsmOutput_TabConstants(InstructionList&)` | 127 | 127/127 |
| 0x08049e70 | `AsmOutput_Emit(InstructionList&)` | 2168 | 2168/2168 |
| 0x0804a6f0 | `__tcf_0` | 16 | 16/16 |
| 0x0804a700 | `global constructors keyed to constantsTabStop` | 31 | 31/31 |
| 0x0804a720 | `__static_initialization_and_destruction_0(int, int)` | 145 | 145/145 |
| 0x0804a7c0 | `__tcf_0` | 16 | 16/16 |
| 0x0804a7d0 | `global constructors keyed to matchStack` | 31 | 31/31 |
| 0x0804a7f0 | `__static_initialization_and_destruction_0(int, int)` | 138 | 138/138 |
| 0x0804a880 | `ASTNode::operator new(unsigned int)` | 86 | 86/86 |
| 0x0804a8e0 | `__tcf_0` | 16 | 16/16 |
| 0x0804a8f0 | `__tcf_1` | 46 | 46/46 |
| 0x0804a920 | `global constructors keyed to ASTNode::mem` | 31 | 31/31 |
| 0x0804a940 | `__static_initialization_and_destruction_0(int, int)` | 393 | 393/393 |
| 0x0804aad0 | `Bind(ASTFunCall*, SymbolTable&)` | 304 | 304/304 |
| 0x0804ac00 | `Bind(ASTStmt*, SymbolTable&)` | 3119 | 3119/3119 |
| 0x0804b830 | `Bind(ASTExpr*, SymbolTable&)` | 959 | 959/959 |
| 0x0804bbf0 | `Bind(ASTLValExpr*, SymbolTable&)` | 911 | 911/911 |
| 0x0804bf80 | `Bind(ASTDecl*, SymbolTable&)` | 2726 | 2726/2726 |
| 0x0804ca30 | `TryOpenFile(char const*)` | 754 | 754/754 |
| 0x0804cd30 | `Bind(MLGameString&, SymbolTable&)` | 2691 | 2691/2691 |
| 0x0804e980 | `Binder_Bind(ASTModule*)` | 552 | 552/552 |
| 0x0804ebb0 | `__tcf_0` | 16 | 16/16 |
| 0x0804ebc0 | `__tcf_1` | 107 | 107/107 |
| 0x0804ec30 | `global constructors keyed to exportModule` | 31 | 31/31 |
| 0x0804ec50 | `std::vector<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>, std::allocator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513> > >::reserve(unsigned int)` | 241 | 241/241 |
| 0x0804ed50 | `void Bind<ASTExpr*>(ASTNodeList<ASTExpr*>&, SymbolTable&)` | 57 | 57/57 |
| 0x0804ed90 | `void Bind<ASTStmt*>(ASTNodeList<ASTStmt*>&, SymbolTable&)` | 57 | 57/57 |
| 0x0804edd0 | `void Bind<ASTVarDecl*>(ASTNodeList<ASTVarDecl*>&, SymbolTable&)` | 57 | 57/57 |
| 0x0804ee10 | `std::vector<Type, std::allocator<Type> >::_M_insert_aux(__gnu_cxx::__normal_iterator<Type*, std::vector<Type, std::allocator<Type> > >, Type const&)` | 525 | 525/525 |
| 0x0804f020 | `MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>::clear()` | 64 | 64/64 |
| 0x0804f060 | `void Bind<MLGameString>(ASTNodeList<MLGameString>&, SymbolTable&)` | 57 | 57/57 |
| 0x0804f0a0 | `void Bind<ASTDecl*>(ASTNodeList<ASTDecl*>&, SymbolTable&)` | 57 | 57/57 |
| 0x0804f0e0 | `Type* std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<Type const*, std::vector<Type, std::allocator<Type> > >, Type*>(__gnu_cxx::__normal_iterator<Type const*, std::vector<Type, std::allocator<Type> > >, __gnu_cxx::__normal_iterator<Type const*, std::vector<Type, std::allocator<Type> > >, Type*, __false_type)` | 79 | 79/79 |
| 0x0804f130 | `MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>* std::vector<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>, std::allocator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513> > >::_M_allocate_and_copy<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>*>(unsigned int, MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>*, MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>*)` | 143 | 143/143 |
| 0x0804f1c0 | `__gnu_cxx::__normal_iterator<Type*, std::vector<Type, std::allocator<Type> > > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<Type*, std::vector<Type, std::allocator<Type> > >, __gnu_cxx::__normal_iterator<Type*, std::vector<Type, std::allocator<Type> > > >(__gnu_cxx::__normal_iterator<Type*, std::vector<Type, std::allocator<Type> > >, __gnu_cxx::__normal_iterator<Type*, std::vector<Type, std::allocator<Type> > >, __gnu_cxx::__normal_iterator<Type*, std::vector<Type, std::allocator<Type> > >, __false_type)` | 86 | 86/86 |
| 0x0804f220 | `MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>* std::__uninitialized_copy_aux<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>*, MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>*>(MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>*, MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>*, MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>*, __false_type)` | 120 | 120/120 |
| 0x0804f2a0 | `operator>>(std::basic_istream<char, std::char_traits<char> >&, Type&)` | 369 | 369/369 |
| 0x0804f420 | `MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>::MLHashTable(MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513> const&)` | 166 | 166/166 |
| 0x0804f4d0 | `__static_initialization_and_destruction_0(int, int)` | 193 | 193/193 |
| 0x0804f5a0 | `IsFoldable(IR::Operator_Data*)` | 41 | 41/41 |
| 0x0804f5d0 | `ConvVal(MLGameString const&, float&)` | 51 | 51/51 |
| 0x0804f610 | `ConvVal(MLGameString const&, int&)` | 60 | 60/60 |
| 0x0804f650 | `ConvVal(MLGameString const&, unsigned int&)` | 60 | 60/60 |
| 0x0804f690 | `Canonize_Reduce(IR::Expr_Data*)` | 955 | 955/955 |
| 0x0804fa50 | `Canonize_Rotate(IR::Expr_Data*)` | 1277 | 1277/1277 |
| 0x0804ff50 | `Canonize2_Reduce(IR::Module_Data*)` | 85 | 85/85 |
| 0x0804ffb0 | `bool Canonize_TryReduceExpr<unsigned int>(IR::Expr_Data*, unsigned int&)` | 359 | 359/359 |
| 0x08050120 | `bool Canonize_TryReduceExpr<int>(IR::Expr_Data*, int&)` | 359 | 359/359 |
| 0x08050290 | `__tcf_0` | 16 | 16/16 |
| 0x080502a0 | `__tcf_1` | 16 | 16/16 |
| 0x080502b0 | `__tcf_2` | 16 | 16/16 |
| 0x080502c0 | `Canonize_FoldExpr(IR::Expr_Data*)` | 410 | 410/410 |
| 0x08050460 | `Canonize_Reduce(IR::Fragment_Data*)` | 224 | 224/224 |
| 0x08050540 | `bool ReduceBinOp<unsigned int>(IR::Operator_Data*, unsigned int const&, unsigned int const&, unsigned int&)` | 315 | 315/315 |
| 0x08050680 | `bool ReduceBinOp<int>(IR::Operator_Data*, int const&, int const&, int&)` | 315 | 315/315 |
| 0x080507c0 | `ConcatenateBinOp(IR::Operator_Data*, MLGameString const&, MLGameString const&)` | 346 | 346/346 |
| 0x08050920 | `Canonize_Reduce(IR::Stmt_Data*)` | 608 | 608/608 |
| 0x08050b80 | `global constructors keyed to IsFoldable(IR::Operator_Data*)` | 31 | 31/31 |
| 0x08050ba0 | `MLHashTable<MLGameString, MLGameString, MLHashFun<MLGameString>, 513>::FindPtr(MLGameString const&)` | 114 | 114/114 |
| 0x08050c20 | `IR::Type_Data::zzzzMakeRTTIWork()` | 5 | 5/5 |
| 0x08050c30 | `IR::Operator_Data::zzzzMakeRTTIWork()` | 5 | 5/5 |
| 0x08050c40 | `IR::Expr_Data::zzzzMakeRTTIWork()` | 5 | 5/5 |
| 0x08050c50 | `IsCommutative(IR::Operator_Data*)` | 66 | 66/66 |
| 0x08050ca0 | `MLHashTable<MLGameString, MLGameString, MLHashFun<MLGameString>, 513>::clear()` | 64 | 64/64 |
| 0x08050ce0 | `__static_initialization_and_destruction_0(int, int)` | 66 | 66/66 |
| 0x08050d30 | `BindInlineAsm(ASTAsmStmt*, SymbolTable&)` | 450 | 450/450 |
| 0x08050f00 | `GenInlineAsm(MLGameString&, std::vector<AsmVariable, std::allocator<AsmVariable> >&, InstructionList&)` | 711 | 711/711 |
| 0x080511d0 | `__tcf_0` | 16 | 16/16 |
| 0x080511e0 | `GetNextWord(char const*)` | 135 | 135/135 |
| 0x08051270 | `global constructors keyed to BindInlineAsm(ASTAsmStmt*, SymbolTable&)` | 31 | 31/31 |
| 0x08051290 | `std::vector<AsmVariable, std::allocator<AsmVariable> >::_M_insert_aux(__gnu_cxx::__normal_iterator<AsmVariable*, std::vector<AsmVariable, std::allocator<AsmVariable> > >, AsmVariable const&)` | 444 | 444/444 |
| 0x08051450 | `__gnu_cxx::__normal_iterator<AsmVariable*, std::vector<AsmVariable, std::allocator<AsmVariable> > > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<AsmVariable*, std::vector<AsmVariable, std::allocator<AsmVariable> > >, __gnu_cxx::__normal_iterator<AsmVariable*, std::vector<AsmVariable, std::allocator<AsmVariable> > > >(__gnu_cxx::__normal_iterator<AsmVariable*, std::vector<AsmVariable, std::allocator<AsmVariable> > >, __gnu_cxx::__normal_iterator<AsmVariable*, std::vector<AsmVariable, std::allocator<AsmVariable> > >, __gnu_cxx::__normal_iterator<AsmVariable*, std::vector<AsmVariable, std::allocator<AsmVariable> > >, __false_type)` | 74 | 74/74 |
| 0x080514a0 | `__static_initialization_and_destruction_0(int, int)` | 138 | 138/138 |
| 0x08051530 | `InstructionList::Add(Instruction*)` | 55 | 55/55 |
| 0x08051570 | `InstructionList::Add(char const*, ...)` | 146 | 146/146 |
| 0x08051610 | `InstructionList::AddB(char const*, ...)` | 146 | 146/146 |
| 0x080516b0 | `InstructionList::AddL(MLGameString const&)` | 107 | 107/107 |
| 0x08051720 | `InstructionList::AddLineComment(int)` | 162 | 162/162 |
| 0x080517d0 | `InstructionList::GenerateImage(unsigned char*)` | 5 | 5/5 |
| 0x080517e0 | `InstructionList::GenLabel(char const*)` | 85 | 85/85 |
| 0x08051840 | `InstructionList::GenTmp(char const*)` | 85 | 85/85 |
| 0x080518a0 | `InstructionList::Print(std::basic_ostream<char, std::char_traits<char> >&)` | 87 | 87/87 |
| 0x08051900 | `Instruction::ToString()` | 9 | 9/9 |
| 0x08051910 | `Instruction::operator new(unsigned int)` | 86 | 86/86 |
| 0x08051970 | `__tcf_0` | 16 | 16/16 |
| 0x08051980 | `__tcf_1` | 46 | 46/46 |
| 0x080519b0 | `global constructors keyed to Instruction::instrData` | 31 | 31/31 |
| 0x080519d0 | `std::vector<Instruction*, std::allocator<Instruction*> >::_M_insert_aux(__gnu_cxx::__normal_iterator<Instruction**, std::vector<Instruction*, std::allocator<Instruction*> > >, Instruction* const&)` | 265 | 265/265 |
| 0x08051ae0 | `__static_initialization_and_destruction_0(int, int)` | 66 | 66/66 |
| 0x08051b30 | `BroadcastMove(IR::Register const&, IR::Register const&, InstructionList&)` | 416 | 416/416 |
| 0x08051cd0 | `AssembleExprReg(IR::Register const&, IR::Expr_Data*, InstructionList&, int)` | 1315 | 1315/1315 |
| 0x08054140 | `AssembleModule(IR::Module_Data*, InstructionList&)` | 89 | 89/89 |
| 0x080541a0 | `__tcf_0` | 16 | 16/16 |
| 0x080541b0 | `AssembleFunCall(IR::FunCallInfo const&, IR::Register const&, MLGameString const&, ASTNodeList<IR::Expr_Data*>&, InstructionList&)` | 919 | 919/919 |
| 0x08054550 | `Assemble(IR::Fragment_Data*, InstructionList&)` | 457 | 457/457 |
| 0x08054720 | `Assemble(IR::Stmt_Data*, InstructionList&)` | 1654 | 1654/1654 |
| 0x08054da0 | `AssembleAssign(IR::Stmt_Data*, InstructionList&)` | 5110 | 5110/5110 |
| 0x080561a0 | `global constructors keyed to BroadcastMove(IR::Register const&, IR::Register const&, InstructionList&)` | 31 | 31/31 |
| 0x080561c0 | `__static_initialization_and_destruction_0(int, int)` | 66 | 66/66 |
| 0x0805a3f0 | `AssembleBinOp(IR::Register const&, IR::Expr_Data*, InstructionList&)` | 193 | 193/193 |
| 0x0805a4c0 | `__tcf_0` | 16 | 16/16 |
| 0x0805a4d0 | `global constructors keyed to AssembleBinOpFloat4(IR::Register const&, IR::Expr_Data*, InstructionList&)` | 31 | 31/31 |
| 0x0805a4f0 | `GetOpType(IR::Expr_Data*)` | 117 | 117/117 |
| 0x0805a570 | `IsAccumulatorable(IR::Operator_Data*)` | 77 | 77/77 |
| 0x0805a5c0 | `__static_initialization_and_destruction_0(int, int)` | 66 | 66/66 |
| 0x0805a610 | `ListFile::Generate(char const*)` | 1206 | 1206/1206 |
| 0x0805aad0 | `ListFile::PrintLine(int, std::basic_ofstream<char, std::char_traits<char> >&)` | 133 | 133/133 |
| 0x0805ab60 | `ListFile::Print(int, int, std::basic_ofstream<char, std::char_traits<char> >&)` | 88 | 88/88 |
| 0x0805abc0 | `ListFile::WriteToFile(char const*)` | 1071 | 1071/1071 |
| 0x0805aff0 | `ListFile::GetNumLines()` | 18 | 18/18 |
| 0x0805b010 | `__tcf_0` | 16 | 16/16 |
| 0x0805b020 | `global constructors keyed to ListFile::Generate(char const*)` | 31 | 31/31 |
| 0x0805b040 | `std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > >::_M_insert_aux(__gnu_cxx::__normal_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> >*, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, std::basic_string<char, std::char_traits<char>, std::allocator<char> > const&)` | 668 | 668/668 |
| 0x0805b2e0 | `__gnu_cxx::__normal_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> >*, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> >*, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, __gnu_cxx::__normal_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> >*, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > > >(__gnu_cxx::__normal_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> >*, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, __gnu_cxx::__normal_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> >*, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, __gnu_cxx::__normal_iterator<std::basic_string<char, std::char_traits<char>, std::allocator<char> >*, std::vector<std::basic_string<char, std::char_traits<char>, std::allocator<char> >, std::allocator<std::basic_string<char, std::char_traits<char>, std::allocator<char> > > > >, __false_type)` | 161 | 161/161 |
| 0x0805b390 | `__static_initialization_and_destruction_0(int, int)` | 66 | 66/66 |
| 0x0805b3e0 | `ParseArguments(int, char**)` | 777 | 777/777 |
| 0x0805b6f0 | `__tcf_0` | 16 | 16/16 |
| 0x0805b700 | `global constructors keyed to inputFileName` | 31 | 31/31 |
| 0x0805b720 | `__static_initialization_and_destruction_0(int, int)` | 66 | 66/66 |
| 0x0805b770 | `Print(ASTFunCall*, std::basic_ostream<char, std::char_traits<char> >&)` | 98 | 98/98 |
| 0x0805b7e0 | `Print(ASTStmt*, std::basic_ostream<char, std::char_traits<char> >&)` | 2231 | 2231/2231 |
| 0x0805c0a0 | `Print(ASTExpr*, std::basic_ostream<char, std::char_traits<char> >&)` | 1089 | 1089/1089 |
| 0x0805c4f0 | `Print(ASTLValExpr*, std::basic_ostream<char, std::char_traits<char> >&)` | 765 | 765/765 |
| 0x0805c7f0 | `Print(ASTDecl*, std::basic_ostream<char, std::char_traits<char> >&)` | 844 | 844/844 |
| 0x0805cb40 | `Printer_UglyPrint(ASTModule*, std::basic_ostream<char, std::char_traits<char> >&)` | 40 | 40/40 |
| 0x0805cb70 | `__tcf_0` | 16 | 16/16 |
| 0x0805cb80 | `global constructors keyed to Print(ASTFunCall*, std::basic_ostream<char, std::char_traits<char> >&)` | 31 | 31/31 |
| 0x0805cba0 | `void Print<ASTExpr*>(ASTNodeList<ASTExpr*>&, std::basic_ostream<char, std::char_traits<char> >&, char const*)` | 80 | 80/80 |
| 0x0805cbf0 | `void Print<ASTStmt*>(ASTNodeList<ASTStmt*>&, std::basic_ostream<char, std::char_traits<char> >&, char const*)` | 80 | 80/80 |
| 0x0805cc40 | `void Print<ASTVarDecl*>(ASTNodeList<ASTVarDecl*>&, std::basic_ostream<char, std::char_traits<char> >&, char const*)` | 80 | 80/80 |
| 0x0805cc90 | `void Print<ASTDecl*>(ASTNodeList<ASTDecl*>&, std::basic_ostream<char, std::char_traits<char> >&, char const*)` | 80 | 80/80 |
| 0x0805cce0 | `__static_initialization_and_destruction_0(int, int)` | 66 | 66/66 |
| 0x08060780 | `__tcf_0` | 16 | 16/16 |
| 0x08060790 | `global constructors keyed to script_debug` | 31 | 31/31 |
| 0x080607b0 | `ASTNode::apa()` | 5 | 5/5 |
| 0x080607c0 | `__static_initialization_and_destruction_0(int, int)` | 66 | 66/66 |
| 0x08060810 | `yyFlexLexer::yylex()` | 1698 | 1698/1698 |
| 0x08060ec0 | `yyFlexLexer::yyFlexLexer(std::basic_istream<char, std::char_traits<char> >*, std::basic_ostream<char, std::char_traits<char> >*)` | 138 | 138/138 |
| 0x08060f50 | `yyFlexLexer::yyFlexLexer(std::basic_istream<char, std::char_traits<char> >*, std::basic_ostream<char, std::char_traits<char> >*)` | 138 | 138/138 |
| 0x08060fe0 | `yyFlexLexer::~yyFlexLexer()` | 78 | 78/78 |
| 0x08061030 | `yyFlexLexer::~yyFlexLexer()` | 78 | 78/78 |
| 0x08061080 | `yyFlexLexer::~yyFlexLexer()` | 78 | 78/78 |
| 0x080610d0 | `yyFlexLexer::switch_streams(std::basic_istream<char, std::char_traits<char> >*, std::basic_ostream<char, std::char_traits<char> >*)` | 96 | 96/96 |
| 0x08061130 | `yyFlexLexer::LexerInput(char*, int)` | 97 | 97/97 |
| 0x080611a0 | `yyFlexLexer::LexerOutput(char const*, int)` | 18 | 18/18 |
| 0x080611c0 | `yyFlexLexer::yy_get_next_buffer()` | 550 | 550/550 |
| 0x080613f0 | `yyFlexLexer::yy_get_previous_state()` | 205 | 205/205 |
| 0x080614c0 | `yyFlexLexer::yy_try_NUL_trans(int)` | 161 | 161/161 |
| 0x08061570 | `yyFlexLexer::yyunput(int, char*)` | 167 | 167/167 |
| 0x08061620 | `yyFlexLexer::yyinput()` | 170 | 170/170 |
| 0x080616d0 | `yyFlexLexer::yyrestart(std::basic_istream<char, std::char_traits<char> >*)` | 93 | 93/93 |
| 0x08061730 | `yyFlexLexer::yy_switch_to_buffer(yy_buffer_state*)` | 75 | 75/75 |
| 0x08061780 | `yyFlexLexer::yy_load_buffer_state()` | 39 | 39/39 |
| 0x080617b0 | `yyFlexLexer::yy_create_buffer(std::basic_istream<char, std::char_traits<char> >*, int)` | 139 | 139/139 |
| 0x08061840 | `yyFlexLexer::yy_delete_buffer(yy_buffer_state*)` | 87 | 87/87 |
| 0x080618a0 | `yyFlexLexer::yy_init_buffer(yy_buffer_state*, std::basic_istream<char, std::char_traits<char> >*)` | 53 | 53/53 |
| 0x080618e0 | `yyFlexLexer::yy_flush_buffer(yy_buffer_state*)` | 80 | 80/80 |
| 0x08061930 | `yyFlexLexer::LexerError(char const*)` | 54 | 54/54 |
| 0x08061970 | `__tcf_0` | 16 | 16/16 |
| 0x08061980 | `global constructors keyed to yyFlexLexer::yylex()` | 31 | 31/31 |
| 0x080619a0 | `FlexLexer::~FlexLexer()` | 14 | 14/14 |
| 0x080619b0 | `FlexLexer::~FlexLexer()` | 18 | 18/18 |
| 0x080619d0 | `__static_initialization_and_destruction_0(int, int)` | 66 | 66/66 |
| 0x08061a20 | `CheckActualParamList(ASTNodeList<ASTExpr*> const&, std::vector<Type, std::allocator<Type> > const&, MLGameString const&)` | 2510 | 2510/2510 |
| 0x080623f0 | `Check(ASTFunCall*)` | 118 | 118/118 |
| 0x08062470 | `Check(ASTStmt*)` | 6119 | 6119/6119 |
| 0x08069be0 | `Check(ASTDecl*)` | 1183 | 1183/1183 |
| 0x0806a080 | `Semant_Check(ASTModule*)` | 40 | 40/40 |
| 0x0806a0b0 | `__tcf_0` | 16 | 16/16 |
| 0x0806a0c0 | `global constructors keyed to CheckActualParamList(ASTNodeList<ASTExpr*> const&, std::vector<Type, std::allocator<Type> > const&, MLGameString const&)` | 31 | 31/31 |
| 0x0806a0e0 | `void Check<ASTVarDecl*>(ASTNodeList<ASTVarDecl*>&)` | 45 | 45/45 |
| 0x0806a110 | `void Check<ASTExpr*>(ASTNodeList<ASTExpr*>&)` | 66 | 66/66 |
| 0x0806a160 | `void Check<ASTStmt*>(ASTNodeList<ASTStmt*>&)` | 45 | 45/45 |
| 0x0806a190 | `void Check<ASTDecl*>(ASTNodeList<ASTDecl*>&)` | 45 | 45/45 |
| 0x0806a1c0 | `Type::IsAssignable(Type const&, bool) const` | 151 | 151/151 |
| 0x0806a260 | `__static_initialization_and_destruction_0(int, int)` | 66 | 66/66 |
| 0x0806a2b0 | `__tcf_0` | 16 | 16/16 |
| 0x0806a2c0 | `global constructors keyed to StdAfx.cppxtsrAa` | 31 | 31/31 |
| 0x0806a2e0 | `__static_initialization_and_destruction_0(int, int)` | 66 | 66/66 |
| 0x0806a330 | `SymbolTable::Enter(MLGameString const&, SymbolTableEntry*)` | 185 | 185/185 |
| 0x0806a3f0 | `SymbolTable::Find(MLGameString const&, bool)` | 115 | 115/115 |
| 0x0806a470 | `SymbolTable::BeginScope()` | 140 | 140/140 |
| 0x0806a500 | `SymbolTable::EndScope()` | 27 | 27/27 |
| 0x0806a520 | `__tcf_0` | 16 | 16/16 |
| 0x0806a530 | `global constructors keyed to SymbolTable::Enter(MLGameString const&, SymbolTableEntry*)` | 31 | 31/31 |
| 0x0806a550 | `std::vector<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>, std::allocator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513> > >::_M_insert_aux(__gnu_cxx::__normal_iterator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>*, std::vector<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>, std::allocator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513> > > >, MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513> const&)` | 746 | 746/746 |
| 0x0806a840 | `__gnu_cxx::__normal_iterator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>*, std::vector<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>, std::allocator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513> > > > std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>*, std::vector<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>, std::allocator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513> > > >, __gnu_cxx::__normal_iterator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>*, std::vector<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>, std::allocator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513> > > > >(__gnu_cxx::__normal_iterator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>*, std::vector<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>, std::allocator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513> > > >, __gnu_cxx::__normal_iterator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>*, std::vector<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>, std::allocator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513> > > >, __gnu_cxx::__normal_iterator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>*, std::vector<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>, std::allocator<MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513> > > >, __false_type)` | 149 | 149/149 |
| 0x0806a8e0 | `MLHashTable<MLGameString, SymbolTableEntry*, MLHashFun<MLGameString>, 513>::FindCopy(MLGameString const&)` | 114 | 114/114 |
| 0x0806a960 | `__static_initialization_and_destruction_0(int, int)` | 66 | 66/66 |
| 0x0806a9b0 | `Translate(Type const&, unsigned int, int)` | 352 | 352/352 |
| 0x0806ab10 | `TranslateCallInfo(ASTFunCall*)` | 644 | 644/644 |
| 0x0806ada0 | `Translate(ASTNodeList<ASTStmt*>&)` | 119 | 119/119 |
| 0x0806ae20 | `Translate(ASTNodeList<ASTExpr*>&)` | 256 | 256/256 |
| 0x0806af20 | `Translate(ASTStmt*)` | 3749 | 3749/3749 |
| 0x0806bdd0 | `TranslateConst(MLGameString const&, Type const&)` | 290 | 290/290 |
| 0x0806bf00 | `Translate(ASTExpr*, unsigned int, int)` | 2501 | 2501/2501 |
| 0x0806c8d0 | `Translate(ASTLValExpr*, unsigned int, int, Type const*)` | 1351 | 1351/1351 |
| 0x0806ce20 | `Translate(ASTDecl*)` | 1170 | 1170/1170 |
| 0x0806d2c0 | `TranslateFrag(ASTDecl*)` | 2659 | 2659/2659 |
| 0x0806dd30 | `TranslateFrag(MLGameString const&)` | 87 | 87/87 |
| 0x0806dd90 | `Translate_Translate(ASTModule*)` | 673 | 673/673 |
| 0x0806e040 | `__tcf_0` | 16 | 16/16 |
| 0x0806e050 | `global constructors keyed to Translate(Type const&, unsigned int, int)` | 31 | 31/31 |
| 0x0806e070 | `void Translate<ASTVarDecl*>(ASTNodeList<ASTVarDecl*>&)` | 45 | 45/45 |
| 0x0806e0a0 | `ASTNodeList<IR::Fragment_Data*> TranslateFragList<ASTVarDecl*>(ASTNodeList<ASTVarDecl*>&)` | 240 | 240/240 |
| 0x0806e190 | `ASTNodeList<IR::Fragment_Data*> TranslateFragList<ASTDecl*>(ASTNodeList<ASTDecl*>&)` | 240 | 240/240 |
| 0x0806e280 | `AsmVariable* std::__uninitialized_copy_aux<__gnu_cxx::__normal_iterator<AsmVariable const*, std::vector<AsmVariable, std::allocator<AsmVariable> > >, AsmVariable*>(__gnu_cxx::__normal_iterator<AsmVariable const*, std::vector<AsmVariable, std::allocator<AsmVariable> > >, __gnu_cxx::__normal_iterator<AsmVariable const*, std::vector<AsmVariable, std::allocator<AsmVariable> > >, AsmVariable*, __false_type)` | 67 | 67/67 |
| 0x0806e2d0 | `IR::UnOperator_Data::zzzzMakeRTTIWork()` | 5 | 5/5 |
| 0x0806e2e0 | `IR::Stmt_Data::zzzzMakeRTTIWork()` | 5 | 5/5 |
| 0x0806e2f0 | `IR::Fragment_Data::zzzzMakeRTTIWork()` | 5 | 5/5 |
| 0x0806e300 | `IR::Module_Data::zzzzMakeRTTIWork()` | 5 | 5/5 |
| 0x0806e310 | `Translate(ASTBinExpr::Operator, Type, unsigned int, unsigned int)` | 663 | 663/663 |
| 0x0806e5b0 | `ASTNodeList<IR::Fragment_Data*> TranslateFragList<MLGameString>(ASTNodeList<MLGameString>&)` | 306 | 306/306 |
| 0x0806e6f0 | `__static_initialization_and_destruction_0(int, int)` | 66 | 66/66 |
| 0x0806e740 | `Value::Value()` | 44 | 44/44 |
| 0x0806e770 | `Value::Value()` | 44 | 44/44 |
| 0x0806e7a0 | `Value::Set(ASTExpr const*)` | 42 | 42/42 |
| 0x0806e7d0 | `Value::Set(ASTConstValExpr const*)` | 455 | 455/455 |
| 0x0806e9a0 | `Value::Set(ASTLValExpr const*)` | 5 | 5/5 |
| 0x0806e9b0 | `Value::operator+(Value const&) const` | 219 | 219/219 |
| 0x0806ea90 | `Value::operator-(Value const&) const` | 221 | 221/221 |
| 0x0806eb70 | `Value::operator*(Value const&) const` | 222 | 222/222 |
| 0x0806ec50 | `Value::operator/(Value const&) const` | 235 | 235/235 |
| 0x0806ed40 | `Value::operator==(Value const&) const` | 254 | 254/254 |
| 0x0806ee40 | `Value::operator!=(Value const&) const` | 254 | 254/254 |
| 0x0806ef40 | `Value::operator>(Value const&) const` | 254 | 254/254 |
| 0x0806f040 | `Value::operator<(Value const&) const` | 254 | 254/254 |
| 0x0806f140 | `Value::operator>=(Value const&) const` | 254 | 254/254 |
| 0x0806f240 | `Value::operator<=(Value const&) const` | 254 | 254/254 |
| 0x0806f340 | `Value::operator&&(Value const&) const` | 325 | 325/325 |
| 0x0806f490 | `Value::operator||(Value const&) const` | 309 | 309/309 |
| 0x0806f5d0 | `Value::operator&(Value const&) const` | 143 | 143/143 |
| 0x0806f660 | `Value::operator|(Value const&) const` | 143 | 143/143 |
| 0x0806f6f0 | `Value::ToString() const` | 221 | 221/221 |
| 0x0806f7d0 | `Value::TypeConvert(Value const&, Value const&, Value&, Value&)` | 220 | 220/220 |
| 0x0806f8b0 | `Value::TypeConvertForce(TypeID, Value const&, Value const&, Value&, Value&)` | 257 | 257/257 |
| 0x0806f9c0 | `__tcf_0` | 16 | 16/16 |
| 0x0806f9d0 | `global constructors keyed to Value::Value()` | 31 | 31/31 |
| 0x0806f9f0 | `__static_initialization_and_destruction_0(int, int)` | 88 | 88/88 |
| 0x0806fa50 | `script_lex()` | 39 | 39/39 |
| 0x0806fa80 | `script_error(char const*)` | 161 | 161/161 |
| 0x0806fb30 | `ParseFile()` | 2059 | 2059/2059 |
| 0x08070340 | `ExportSymbols(ASTModule*)` | 4583 | 4583/4583 |
| 0x08071530 | `main` | 63 | 63/63 |
| 0x08071570 | `__tcf_0` | 16 | 16/16 |
| 0x08071580 | `global constructors keyed to currFileName` | 31 | 31/31 |
| 0x080715a0 | `MLHashTable<int, int, MLHashFun<int>, 513>::clear()` | 64 | 64/64 |
| 0x080715e0 | `MLGameStringData::MLGameStringData(char const*, bool)` | 111 | 111/111 |
| 0x08071650 | `MLGameStringData::MLGameStringData(char const*, bool)` | 111 | 111/111 |
| 0x080716c0 | `MLGameString::MLGameString()` | 14 | 14/14 |
| 0x080716d0 | `MLGameString::MLGameString()` | 14 | 14/14 |
| 0x080716e0 | `MLGameString::MLGameString(char const*, bool)` | 52 | 52/52 |
| 0x08071720 | `MLGameString::MLGameString(char const*, bool)` | 52 | 52/52 |
| 0x08071760 | `MLGameString::MLGameString(MLGameString const&)` | 15 | 15/15 |
| 0x08071770 | `MLGameString::MLGameString(MLGameString const&)` | 15 | 15/15 |
| 0x08071780 | `MLGameString::MLGameString(MLTempString const&)` | 49 | 49/49 |
| 0x080717c0 | `MLGameString::MLGameString(MLTempString const&)` | 49 | 49/49 |
| 0x08071800 | `MLGameString::c_str() const` | 13 | 13/13 |
| 0x08071810 | `MLGameStringTable::Get()` | 106 | 106/106 |
| 0x08071880 | `MLGameStringTable::Add(char const*, bool)` | 263 | 263/263 |
| 0x08071990 | `MLHashFun<MLGameString>::Hash(MLGameString const&)` | 20 | 20/20 |
| 0x080719b0 | `MLHashFun<MLGameString>::IsEqual(MLGameString const&, MLGameString const&)` | 24 | 24/24 |
| 0x080719d0 | `MLTempStringData::Get()` | 77 | 77/77 |
| 0x08071a20 | `MLTempStringData::FormatString(char const*, ...)` | 35 | 35/35 |
| 0x08071a50 | `MLTempStringData::VFormatString(char const*, char*)` | 238 | 238/238 |
| 0x08071b40 | `MLTempString::MLTempString(char const*, ...)` | 110 | 110/110 |
| 0x08071bb0 | `MLTempString::MLTempString(char const*, ...)` | 110 | 110/110 |
| 0x08071c20 | `MLTempString::MLTempString()` | 101 | 101/101 |
| 0x08071c90 | `MLTempString::MLTempString()` | 102 | 102/102 |
| 0x08071d00 | `MLTempString::Set(char const*, ...)` | 117 | 117/117 |
| 0x08071d80 | `MLTempString::operator+=(MLTempString const&)` | 53 | 53/53 |
| 0x08071dc0 | `MLTempString::operator+(MLTempString const&)` | 58 | 58/58 |
| 0x08071e00 | `__tcf_0` | 22 | 22/22 |
| 0x08071e20 | `MLHashTable<char const*, MLGameStringData*, MLHashFun<char const*>, 513>::FindCopy(char const* const&)` | 114 | 114/114 |
| 0x08071ea0 | `MLHashTable<char const*, MLGameStringData*, MLHashFun<char const*>, 513>::clear()` | 64 | 64/64 |
| 0x08071ee0 | `MLHashFun<char const*>::Hash(char const* const&)` | 86 | 86/86 |
| 0x08071f40 | `MLHashFun<char const*>::IsEqual(char const* const&, char const* const&)` | 40 | 40/40 |
| 0x08071f70 | `__libc_csu_init` | 84 | 84/84 |
| 0x08071fd0 | `__libc_csu_fini` | 80 | 80/80 |

This inventory is a dated verification snapshot. The historical source
compiler and original vendor reference are obtained separately and
are not committed. To regenerate: run both compiler-specific exact and
partial checkpoint suites, then this report renderer with both reports.
