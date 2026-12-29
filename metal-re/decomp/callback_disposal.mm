/* 26B131 arm64e: libc++ __function::__func<...>::destroy_deallocate.
 * The heap object is deleted through the type-erased base. Only the virtual
 * destructor slots are needed here. The complete function signature matters:
 * Clang derives both pointer-authentication discriminators from the C++ types.
 * These declarations are an ABI model for this translation unit only.
 */
namespace std { inline namespace __1 {
namespace __function {
template<class Signature> struct __base { virtual ~__base(); };
}
template<class T> class optional;
template<class T> class allocator;
template<class T> struct char_traits;
template<class T, class Traits, class Alloc> class basic_string;
template<class T, class Traits> class basic_ostream;
template<class T, class Alloc> class vector;
template<class T, class Alloc> class deque;
template<class T, class U> struct pair;
template<class Sig> class function;
template<class T, unsigned long Extent> class span;
}}

template<class Sig> using Callback = std::__function::__base<Sig>;
using String = std::basic_string<char, std::char_traits<char>, std::allocator<char>>;
using Bytes = std::span<unsigned char, ~0UL>;
template<class T> using Vector = std::vector<T, std::allocator<T>>;

namespace DriverArgumentOffset { enum SectionType : unsigned; }
struct IOGPUMetalResource;
struct RIANodeHeaderGen1;
class Builder;
namespace AGX {
template<class E, class C, class O, class Cmd> class BlitContext;
template<class E, class C, class O> class LegacyBlitContext;
template<class E, class C, class O> struct DynamicLoader { struct ExternalSymbolInfo; };
}

// These callbacks vary by GPU family even when the lambda bodies are identical.
#define AGX_CALLBACKS(Arch, Geometry)                                           \
    namespace AGX::Arch {                                                       \
        struct Encoders; struct Classes; struct ObjClasses; struct CommandEncoding; \
        struct HWTessellationContextA; struct HWTessellationContextB;           \
        struct Geometry##GeometryPipelineContextA; struct Geometry##GeometryPipelineContextB; \
        struct Framebuffer; struct RenderContextB;                              \
        using Blit = BlitContext<Encoders, Classes, ObjClasses, CommandEncoding>; \
        using Legacy = LegacyBlitContext<Encoders, Classes, ObjClasses>;        \
        using Symbols = DynamicLoader<Encoders, Classes, ObjClasses>;           \
    }                                                                           \
    extern "C" {                                                                \
        void dispose_##Arch##_blit(Callback<void(AGX::Arch::Blit *&)> *p) { delete p; } \
        void dispose_##Arch##_legacy(Callback<void(AGX::Arch::Legacy *&)> *p) { delete p; } \
        void dispose_##Arch##_link(Callback<void(AGX::Arch::Symbols::ExternalSymbolInfo &, unsigned)> *p) { delete p; } \
        void dispose_##Arch##_tess_a(Callback<AGX::Arch::HWTessellationContextA *()> *p) { delete p; } \
        void dispose_##Arch##_tess_b(Callback<AGX::Arch::HWTessellationContextB *()> *p) { delete p; } \
        void dispose_##Arch##_geom_a(Callback<AGX::Arch::Geometry##GeometryPipelineContextA *()> *p) { delete p; } \
        void dispose_##Arch##_geom_b(Callback<AGX::Arch::Geometry##GeometryPipelineContextB *()> *p) { delete p; } \
        void dispose_##Arch##_frame(Callback<void(AGX::Arch::Framebuffer *)> *p) { delete p; } \
        void dispose_##Arch##_render(Callback<void(AGX::Arch::RenderContextB *)> *p) { delete p; } \
    }

AGX_CALLBACKS(G13, SW)
AGX_CALLBACKS(G14, SW)
AGX_CALLBACKS(G15, HW)
AGX_CALLBACKS(HAL200, HW)
AGX_CALLBACKS(HAL300, HW)
AGX_CALLBACKS(HAL400, HW)
#undef AGX_CALLBACKS

namespace llvm {
class LogicalResult;
class APInt;
class CallInst;
class DiagnosticInfo;
class Function;
class FunctionType;
class GlobalValue;
class Metadata;
class Module;
class PointerType;
class StringRef;
class StructType;
class Type;
class Value;
template<class T> class SmallVectorImpl;
template<class T> class SmallPtrSetImpl;
}
namespace mlir {
class Attribute;
class Dialect;
class MLIRContext;
class Operation;
class OpPassManager;
class Pass;
class Type;
class WalkResult;
}
class ast_manager;
class params_ref;
class dependent_expr_simplifier;
class dependent_expr_state;
class expr;
class tactic;
template<class T, class Manager> class ref_vector;
using ExprList = ref_vector<expr, ast_manager>;
using ConvertType = std::optional<llvm::LogicalResult>(mlir::Type, llvm::SmallVectorImpl<mlir::Type> &);
using Simplifier = dependent_expr_simplifier *(ast_manager &, const params_ref &, dependent_expr_state &);

extern "C" {
void dispose_section(Callback<const char *(DriverArgumentOffset::SectionType)> *p) { delete p; }
void dispose_resource(Callback<void(const IOGPUMetalResource *)> *p) { delete p; }
void dispose_node(Callback<void(unsigned, const RIANodeHeaderGen1 &)> *p) { delete p; }
void dispose_bytes(Callback<void(Bytes)> *p) { delete p; }
void dispose_make_builder(Callback<Builder *()> *p) { delete p; }
void dispose_use_builder(Callback<void(Builder *)> *p) { delete p; }
void dispose_formatter(Callback<String(unsigned long long)> *p) { delete p; }
void dispose_formatter_pair(Callback<String(unsigned long long, unsigned long long)> *p) { delete p; }
void dispose_opaque(Callback<void(void *)> *p) { delete p; }
void dispose_action(Callback<void()> *p) { delete p; }

void dispose_converter(Callback<ConvertType> *p) { delete p; }
void dispose_legal(Callback<std::optional<bool>(mlir::Operation *)> *p) { delete p; }
void dispose_operation(Callback<void(mlir::Operation *)> *p) { delete p; }
void dispose_pass(Callback<bool(mlir::Pass *, mlir::Operation *)> *p) { delete p; }
void dispose_types(Callback<bool(mlir::Type, mlir::Type)> *p) { delete p; }
void dispose_dialect(Callback<mlir::Dialect *(mlir::MLIRContext *)> *p) { delete p; }
void dispose_walk(Callback<mlir::WalkResult(mlir::Attribute)> *p) { delete p; }
void dispose_int_range(Callback<std::optional<llvm::APInt>(const llvm::APInt &, const llvm::APInt &)> *p) { delete p; }
void dispose_bool_option(Callback<void(const bool &)> *p) { delete p; }
void dispose_string_option(Callback<void(const String &)> *p) { delete p; }
void dispose_int_option(Callback<void(const long long &)> *p) { delete p; }
void dispose_uint_option(Callback<void(const unsigned &)> *p) { delete p; }

void dispose_simplifier(Callback<Simplifier> *p) { delete p; }
void dispose_tactic(Callback<tactic *(ast_manager &, const params_ref &)> *p) { delete p; }
void dispose_predicate(Callback<bool(int)> *p) { delete p; }
void dispose_test(Callback<bool(expr *)> *p) { delete p; }
void dispose_expr(Callback<expr *()> *p) { delete p; }
void dispose_unary(Callback<expr *(expr *)> *p) { delete p; }
void dispose_binary(Callback<expr *(expr *, expr *)> *p) { delete p; }
void dispose_circuit(Callback<void(unsigned, expr *const *, ExprList &)> *p) { delete p; }
void dispose_circuit_pair(Callback<void(unsigned, expr *const *, expr *const *, ExprList &)> *p) { delete p; }
}

// AIR lowering, GLD translation, and the AGX compiler use the same base ABI.
namespace clang::metalfe { enum AIRIntrinsicID : unsigned; }
struct AGCDeserializedReply;
struct ResourceIntrinsic;
struct TensorOperationContext;
struct FragmentOutputConfiguration;
struct AGCLLVMBuilder { struct WriteFramebufferArgs; struct InsertPoint; };
struct AGCArgumentBuffer { struct Field; };
struct _CompilerData;
struct section_64;
class AGCLLVMTargetBuilder;
class AGCLLVMTargetLowerer;
class AGCLLVMGen5TargetLowerer;
class AGCLLVMUserObject;
class MTLIRBuilder;
struct FunctionOutputArgument;
struct FunctionForwardArgument;
struct _PPStreamToken;
struct PackedInput;
struct VaryingInfo;
enum MTLVertexFormat : unsigned long;
using OutputStream = std::basic_ostream<char, std::char_traits<char>>;
using ValueQueue = std::deque<llvm::Value *, std::allocator<llvm::Value *>>;
using SlabWrite = void(llvm::Value *&, llvm::Value *, llvm::Value *, llvm::Value *, llvm::Value *, llvm::Value *,
                       llvm::Type *, llvm::Value *, bool, ValueQueue &, unsigned short);
using Gen5Lower = llvm::Value *(AGCLLVMGen5TargetLowerer &, AGCLLVMBuilder::InsertPoint, llvm::Value *, llvm::Value *);
using TensorPass = bool(llvm::Module &, AGCLLVMUserObject *, AGCLLVMTargetBuilder *, const Vector<TensorOperationContext> &);
using WriteOutput = void(const AGCLLVMBuilder::WriteFramebufferArgs &, const FragmentOutputConfiguration &);
using ResolveMembers = void(unsigned, unsigned, unsigned, unsigned, llvm::StringRef, llvm::StringRef,
                            llvm::Metadata *, llvm::Metadata *, unsigned, unsigned);
using LinkInputs = void(llvm::Module *, unsigned, unsigned, unsigned, const Vector<PackedInput> &, const Vector<VaryingInfo> &);
using LinkVaryings = void(llvm::Module *, unsigned, unsigned, unsigned, unsigned, const Vector<VaryingInfo> &);
using ParseOutput = llvm::Value *(llvm::Value *, llvm::Value *, const FunctionOutputArgument &);
using ParseInput = llvm::Value *(llvm::Function *, llvm::Function *, const FunctionForwardArgument &, unsigned);

extern "C" {
void dispose_function(Callback<void(llvm::Function *)> *p) { delete p; }
void dispose_diagnostic(Callback<void(const llvm::DiagnosticInfo &)> *p) { delete p; }
void dispose_check_function(Callback<bool(const llvm::Function *)> *p) { delete p; }
void dispose_intrinsic(Callback<void(llvm::Function *, clang::metalfe::AIRIntrinsicID)> *p) { delete p; }
void dispose_reply(Callback<void(const AGCDeserializedReply &)> *p) { delete p; }
void dispose_filter(Callback<bool(ResourceIntrinsic)> *p) { delete p; }
void dispose_resource_value(Callback<llvm::Value *(ResourceIntrinsic, unsigned)> *p) { delete p; }
void dispose_value(Callback<llvm::Value *()> *p) { delete p; }
void dispose_tensor_pass(Callback<TensorPass> *p) { delete p; }
void dispose_slab(Callback<SlabWrite> *p) { delete p; }
void dispose_gen5(Callback<Gen5Lower> *p) { delete p; }
void dispose_ostream(Callback<void(OutputStream *)> *p) { delete p; }
void dispose_prefix(Callback<void(llvm::Type *, llvm::SmallVectorImpl<unsigned> &, unsigned)> *p) { delete p; }
void dispose_flag(Callback<bool(const llvm::Value *)> *p) { delete p; }
void dispose_write(Callback<WriteOutput> *p) { delete p; }
void dispose_serialize(Callback<void(const _CompilerData &, section_64 *&, unsigned)> *p) { delete p; }
void dispose_message(Callback<void(unsigned, llvm::StringRef)> *p) { delete p; }
void dispose_struct_type(Callback<llvm::StructType *(llvm::StructType *)> *p) { delete p; }
void dispose_pointer_type(Callback<llvm::PointerType *(llvm::PointerType *)> *p) { delete p; }
void dispose_function_type(Callback<llvm::FunctionType *(llvm::FunctionType *)> *p) { delete p; }
void dispose_type(Callback<llvm::Type *(llvm::Type *)> *p) { delete p; }
void dispose_lower(Callback<void(AGCLLVMTargetLowerer &, llvm::CallInst *, bool)> *p) { delete p; }
void dispose_field(Callback<void(const AGCArgumentBuffer::Field *)> *p) { delete p; }
void dispose_visit(Callback<bool(llvm::Value *, llvm::SmallPtrSetImpl<llvm::Value *> &)> *p) { delete p; }
void dispose_metadata(Callback<void(llvm::Metadata *)> *p) { delete p; }
void dispose_builder(Callback<llvm::Value *(MTLIRBuilder &)> *p) { delete p; }
void dispose_members(Callback<ResolveMembers> *p) { delete p; }
void dispose_inputs(Callback<LinkInputs> *p) { delete p; }
void dispose_varyings(Callback<LinkVaryings> *p) { delete p; }
void dispose_output(Callback<ParseOutput> *p) { delete p; }
void dispose_input(Callback<ParseInput> *p) { delete p; }
void dispose_vertex(Callback<void(const _PPStreamToken *, MTLVertexFormat, unsigned long)> *p) { delete p; }
void dispose_entry(Callback<llvm::Value *(llvm::Function *)> *p) { delete p; }
void dispose_global(Callback<bool(const llvm::GlobalValue &)> *p) { delete p; }
void dispose_merge(Callback<void(const llvm::Type *, llvm::Value *)> *p) { delete p; }
void dispose_open(Callback<int(void **, const char *, void *)> *p) { delete p; }
void dispose_write_bytes(Callback<int(void *, void *, unsigned long)> *p) { delete p; }
void dispose_close(Callback<int(void *)> *p) { delete p; }
void dispose_flush(Callback<int(void *, char **)> *p) { delete p; }
}

namespace std::experimental::fundamentals_v3 { template<class T, class E> class expected; }
namespace WGSL {
class Type;
class CompilationMessage;
namespace AST { class ElaboratedTypeExpression; }
namespace Graph { class Node; }
}
using CheckedType = std::experimental::fundamentals_v3::expected<const WGSL::Type *, WGSL::CompilationMessage>;
enum GTFunctionIndex : unsigned;
struct GTSMMTLFunctionHandle;
namespace ShaderDebugger::Metadata { struct MDSerializerLLVM3XXX { struct TracepointContext; }; }
extern "C" {
void dispose_type_checker(Callback<CheckedType(WGSL::AST::ElaboratedTypeExpression &)> *p) { delete p; }
void dispose_graph_node(Callback<void(WGSL::Graph::Node &, unsigned)> *p) { delete p; }
void dispose_function_handle(Callback<void(GTFunctionIndex, const GTSMMTLFunctionHandle *, unsigned long)> *p) { delete p; }
void dispose_ranges(Callback<void(unsigned long, unsigned long)> *p) { delete p; }
void dispose_tracepoint(Callback<void(ShaderDebugger::Metadata::MDSerializerLLVM3XXX::TracepointContext *)> *p) { delete p; }
}

// ARC ownership and protocol qualification are part of the library signature.
@protocol MTLFunction, MTLComputePipelineState, MTLLibrary, MTLBinaryArchive;
struct PipelineKey;
struct _MTLFunction;
struct MTLPipelineLibrarySerializer { struct FunctionReference; };
namespace AccelerationStructureViewer { struct IntersectionFunction; }
using LibraryResult = std::pair<id<MTLLibrary> __strong, id<MTLBinaryArchive> __strong>;
using VisitIntersection = void(unsigned long, bool, id<MTLFunction>, AccelerationStructureViewer::IntersectionFunction *);
extern "C" {
void dispose_pipeline(Callback<id<MTLComputePipelineState>()> *p) { delete p; }
void dispose_pipeline_key(Callback<id<MTLComputePipelineState>(const PipelineKey &)> *p) { delete p; }
void dispose_library(Callback<LibraryResult()> *p) { delete p; }
void dispose_function_name(Callback<String(id<MTLFunction>)> *p) { delete p; }
void dispose_function_reference(Callback<MTLPipelineLibrarySerializer::FunctionReference(_MTLFunction *)> *p) { delete p; }
void dispose_intersection(Callback<VisitIntersection> *p) { delete p; }
}

namespace sat { class literal; class clause; }
namespace sls { class bvect; class bv_valuation; }
namespace euf { class enode; }
class rational;
template<class T, class Size> class svector;
template<class T, class Manager> class obj_ref;
using Rewrite = void(mlir::Operation *, mlir::Operation *, const std::function<void()> &);
extern "C" {
void dispose_literals(Callback<void(const svector<sat::literal, unsigned> &)> *p) { delete p; }
void dispose_repair(Callback<void(sls::bvect &, const sls::bv_valuation &)> *p) { delete p; }
void dispose_merge_nodes(Callback<void(euf::enode *, euf::enode *)> *p) { delete p; }
void dispose_index_test(Callback<bool(unsigned)> *p) { delete p; }
void dispose_coefficient(Callback<rational(unsigned)> *p) { delete p; }
void dispose_circuit_index(Callback<void(unsigned, expr *const *, unsigned, ExprList &)> *p) { delete p; }
void dispose_clause(Callback<bool(sat::clause *)> *p) { delete p; }
void dispose_circuit_result(Callback<void(unsigned, expr *const *, expr *const *, obj_ref<expr, ast_manager> &)> *p) { delete p; }
void dispose_rewrite(Callback<Rewrite> *p) { delete p; }
void dispose_dimension(Callback<long long(unsigned long)> *p) { delete p; }
void dispose_pass_manager(Callback<void(mlir::OpPassManager &)> *p) { delete p; }
}

// Additional repeated MPSGraph MLIR, ANE, and Z3 callback signatures.
namespace std::inline __1 { template<class T> class shared_ptr; }
namespace mlir {
class Value;
struct TypeConverter { struct AttributeConversionResult; };
namespace func { class CallOp; }
namespace anec { class ANECDictionary; enum Family : unsigned; }
namespace mps { enum ConstantAttributeConversionType : unsigned; enum LayoutConversionType : unsigned; }
enum GreedySimplifyRegionLevel : unsigned;
}
namespace mpsgraph { enum ShapeFuncCallKind : unsigned; }
namespace mbp { class term; }
namespace dd { struct solver { struct equation; }; }
namespace sat { class cut; }
namespace nla { class nex; }
namespace lp { class explanation; }
template<class C> struct dependency_manager { struct dependency; };
template<class T> struct scoped_dependency_manager { struct config; };
using AnecDict = std::shared_ptr<mlir::anec::ANECDictionary>;
using ShapeCall = void(mlir::func::CallOp, mpsgraph::ShapeFuncCallKind, llvm::StringRef,
                       Vector<unsigned>, Vector<mlir::Value>);
using AttrWalkPair = std::optional<std::pair<mlir::Attribute, mlir::WalkResult>>;
using AttrConvRes = mlir::TypeConverter::AttributeConversionResult;
using DepPtr = dependency_manager<scoped_dependency_manager<unsigned>::config>::dependency *;

extern "C" {
void dispose_anec_dict(Callback<AnecDict(AnecDict)> *p) { delete p; }
void dispose_shape_call(Callback<ShapeCall> *p) { delete p; }
void dispose_attr_walk_opt(Callback<AttrWalkPair(mlir::Attribute)> *p) { delete p; }
void dispose_mps_const_conv(Callback<void(const mlir::mps::ConstantAttributeConversionType &)> *p) { delete p; }
void dispose_mps_layout_conv(Callback<void(const mlir::mps::LayoutConversionType &)> *p) { delete p; }
void dispose_int_opt(Callback<void(const int &)> *p) { delete p; }
void dispose_ulong_opt(Callback<void(const unsigned long &)> *p) { delete p; }
void dispose_ull_opt(Callback<void(const unsigned long long &)> *p) { delete p; }
void dispose_anec_family_opt(Callback<void(const mlir::anec::Family &)> *p) { delete p; }
void dispose_greedy_level_opt(Callback<void(const mlir::GreedySimplifyRegionLevel &)> *p) { delete p; }
void dispose_attr_conv(Callback<AttrConvRes(mlir::Type, mlir::Attribute)> *p) { delete p; }
void dispose_expr_refs(Callback<bool(expr *, expr *&, expr *&)> *p) { delete p; }
void dispose_enode(Callback<void(euf::enode *)> *p) { delete p; }
void dispose_mbp_term(Callback<bool(mbp::term *)> *p) { delete p; }
void dispose_dd_eq(Callback<bool(dd::solver::equation &, bool &)> *p) { delete p; }
void dispose_sat_cut(Callback<void(unsigned, const sat::cut &)> *p) { delete p; }
void dispose_sat_lit_vec(Callback<void(sat::literal, const svector<sat::literal, unsigned> &)> *p) { delete p; }
void dispose_sat_lit4(Callback<void(sat::literal, sat::literal, sat::literal, sat::literal)> *p) { delete p; }
void dispose_nla_nex(Callback<bool(const nla::nex *)> *p) { delete p; }
void dispose_uint_str(Callback<String(unsigned)> *p) { delete p; }
void dispose_nla_nex2(Callback<bool(const nla::nex *, const nla::nex *)> *p) { delete p; }
void dispose_lp_expl(Callback<void(const lp::explanation &)> *p) { delete p; }
void dispose_sls_bvect(Callback<bool(const sls::bvect &)> *p) { delete p; }
void dispose_os_ptr(Callback<void(OutputStream &, void *)> *p) { delete p; }
void dispose_dep_ptr(Callback<DepPtr()> *p) { delete p; }
void dispose_lit_vec_ret(Callback<svector<sat::literal, unsigned>()> *p) { delete p; }
}
