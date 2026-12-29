/* Instruction-matching PURE-RAW PAC virtual-destructor disposers for
 * 26B131-arm64e libLLVMContainer.dylib and libLLVM-32023.dylib
 * (_LLVMDisposeExecutionEngine, _LLVMDisposeMemoryBuffer,
 * _LLVMDisposeTargetMachine, _LLVMDisposeBinary, _LLVMDisposePassManager,
 * and llvm::object_deleter<...>::call).
 */

namespace llvm {
class ExecutionEngine { public: virtual ~ExecutionEngine(); };
class MemoryBuffer { public: virtual ~MemoryBuffer(); };
class TargetMachine { public: virtual ~TargetMachine(); };
namespace object {
class Binary { public: virtual ~Binary(); };
}
class PassManagerBase { public: virtual ~PassManagerBase(); };
namespace legacy {
class PassManagerBase { public: virtual ~PassManagerBase(); };
}
class TargetData { public: virtual ~TargetData(); };
class RTDyldMemoryManager { public: virtual ~RTDyldMemoryManager(); };
}

extern "C" {
void ldp_dispose_ee(llvm::ExecutionEngine *p) { delete p; }
void ldp_dispose_membuf(llvm::MemoryBuffer *p) { delete p; }
void ldp_dispose_tm(llvm::TargetMachine *p) { delete p; }
void ldp_dispose_bin(llvm::object::Binary *p) { delete p; }
void ldp_dispose_pm(llvm::PassManagerBase *p) { delete p; }
void ldp_dispose_legacy_pm(llvm::legacy::PassManagerBase *p) { delete p; }
void ldp_dispose_td(llvm::TargetData *p) { delete p; }
void ldp_dispose_rtdyld(llvm::RTDyldMemoryManager *p) { delete p; }
}
