/**
 * @file llcg.cpp
 * @brief Experimental LLVM IR backend for the BCPL compiler
 * @author BCPL Compiler Team
 * @copyright Copyright (c) 2012 Robert Nordier. All rights reserved.
 *
 * This file implements an experimental backend that generates LLVM IR
 * (Intermediate Representation) from OCODE. This backend is a proof-of-concept
 * demonstrating how the BCPL compiler can target modern compiler
 * infrastructures.
 *
 * ## Current Status
 * This is an intentionally incomplete implementation that serves as:
 * - A demonstration of the compiler's extensible backend architecture
 * - A foundation for future LLVM-based optimizations
 * - An example of integrating with the LLVM-C API
 *
 * ## Architecture
 * The backend processes OCODE instructions and translates them to LLVM IR,
 * which can then be optimized by LLVM's optimization passes and compiled
 * to native code for any target supported by LLVM.
 *
 * ## Limitations
 * Currently only a minimal subset of OCODE is supported. A complete
 * implementation would require:
 * - Full OCODE instruction coverage
 * - BCPL runtime system integration
 * - Proper memory management
 * - Exception handling
 * - Debugging information generation
 */

#include <llvm-c/Analysis.h>
#include <llvm-c/Core.h>
#include <llvm-c/Target.h>
#include <llvm-c/TargetMachine.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern "C" {
#include "ir/ocode/reader.h"
#include "oc.h"
}

/**
 * @brief Global LLVM context and code generation state
 *
 * These variables maintain the LLVM compilation context throughout
 * the code generation process.
 */
static LLVMModuleRef module; /**< LLVM module containing generated IR */
static LLVMBuilderRef builder; /**< LLVM IR builder for instruction generation */
static LLVMValueRef func; /**< Current function being generated */
static LLVMValueRef locals_arr; /**< i32* locals base */
static LLVMValueRef globals_arr; /**< [1024 x i32] * global */

#include <vector>
#include <unordered_map>

static std::vector<LLVMValueRef> vstack;
static std::unordered_map<int, LLVMBasicBlockRef> label_blocks;

static LLVMValueRef pop() {
  if (vstack.empty()) return nullptr;
  LLVMValueRef v = vstack.back();
  vstack.pop_back();
  return v;
}
static void push(LLVMValueRef v) { vstack.push_back(v); }

static int expected_delta_known(int op, int &delta) {
  // optab1: pops (0,1,2). optab2: pushes (0,1,2=stack set, 3=stack size+1) — only 0/1 treated here.
  if (op < 0) return 0;
  int pops = optab1(op);
  int pushes = optab2(op);
  if (pops < 0) pops = 0;
  if (pushes == 0 || pushes == 1) { delta = pushes - pops; return 1; }
  return 0;
}

/**
 * @brief Initialize the LLVM module and compilation context
 *
 * Sets up the LLVM environment, creates a module, and initializes
 * the IR builder. This function must be called before any code
 * generation can occur.
 *
 * The initialization process:
 * 1. Initializes target-specific components only
 * 2. Creates a new LLVM module
 * 3. Sets up the main function and entry block
 * 4. Initializes the IR builder
 */
static void init_module(void) {
  // Initialize only necessary components to avoid linking issues
  LLVMInitializeNativeTarget();
  LLVMInitializeNativeAsmPrinter();

  module = LLVMModuleCreateWithName("bcpl_module");
  LLVMTypeRef fn_type = LLVMFunctionType(LLVMInt32Type(), NULL, 0, 0);
  func = LLVMAddFunction(module, "main", fn_type);
  LLVMBasicBlockRef entry = LLVMAppendBasicBlock(func, "entry");
  builder = LLVMCreateBuilder();
  LLVMPositionBuilderAtEnd(builder, entry);

  // Setup locals as i32[1024] on stack
  LLVMValueRef n = LLVMConstInt(LLVMInt32Type(), 1024, 0);
  locals_arr = LLVMBuildArrayAlloca(builder, LLVMInt32Type(), n, "locals");

  // Setup globals as module [1024 x i32]
  LLVMTypeRef gTy = LLVMArrayType(LLVMInt32Type(), 1024);
  globals_arr = LLVMAddGlobal(module, gTy, "globals");
  LLVMSetInitializer(globals_arr, LLVMConstNull(gTy));
}

/**
 * @brief Finalize the LLVM module and clean up resources
 *
 * Completes the current function with a return statement and
 * cleans up the IR builder. This function should be called
 * after all OCODE has been processed.
 */
static void finish_module(void) {
  LLVMBuildRet(builder, LLVMConstInt(LLVMInt32Type(), 0, 0));
  LLVMDisposeBuilder(builder);
}

/**
 * @brief Translate OCODE instructions to LLVM IR
 * @param in Input stream containing OCODE instructions
 *
 * This function reads OCODE instructions from the input stream and
 * generates corresponding LLVM IR. Currently only a minimal subset
 * of operations is implemented as a proof of concept.
 *
 * ## Implementation Notes
 * - A complete implementation would maintain a value stack
 * - Each OCODE operation would manipulate LLVM Values
 * - Control flow would be handled with LLVM BasicBlocks
 * - Memory operations would use LLVM's memory model
 *
 * @todo Implement remaining OCODE operations
 * @todo Add proper error handling
 * @todo Implement BCPL calling conventions
 */
static void translate(FILE *in) {
  char buf[256];
  while (fgets(buf, sizeof(buf), in)) {
    if (strncmp(buf, "S_MULT", 6) == 0) {
      /* placeholder: multiply top two stack values */
      /* real implementation would manipulate a stack of LLVM Values */
    }
    /* many opcodes are unimplemented and ignored */
  }
}

/**
 * @brief Main entry point for the LLVM code generator
 * @return Exit status (0 for success)
 *
 * This function orchestrates the LLVM IR generation process:
 * 1. Initializes the LLVM module and context
 * 2. Translates OCODE from stdin to LLVM IR
 * 3. Finalizes the module
 * 4. Outputs the generated IR to stdout
 * 5. Cleans up resources
 */
int main(void) {
  init_module();

  // Prefer unified OCODE reader when available
  ocode_reader* rdr = ocode_reader_create(stdin);
  if (rdr) {
    ocode_inst inst;
    while (ocode_reader_next(rdr, &inst) > 0) {
      // Handle labels as basic blocks
      if (inst.has_label) {
        LLVMBasicBlockRef bb;
        auto it = label_blocks.find(inst.label);
        if (it == label_blocks.end()) {
          bb = LLVMAppendBasicBlock(func, (std::string("L") + std::to_string(inst.label)).c_str());
          label_blocks[inst.label] = bb;
        } else {
          bb = it->second;
        }
        LLVMPositionBuilderAtEnd(builder, bb);
      }

      size_t before = vstack.size();
      switch (inst.op) {
        // Address ops: compute pointers
        case S_LLP: // parameter pointer → using locals array
        case S_LLL: {
          LLVMValueRef idx = pop();
          if (idx) {
            LLVMValueRef ptr = LLVMBuildInBoundsGEP2(builder, LLVMInt32Type(), locals_arr, &idx, 1, "aptr");
            push(ptr);
          }
          break;
        }
        case S_LLG: {
          LLVMValueRef idx = pop();
          if (idx) {
            LLVMTypeRef gTy = LLVMArrayType(LLVMInt32Type(), 1024);
            LLVMValueRef zero = LLVMConstInt(LLVMInt32Type(), 0, 0);
            LLVMValueRef idxs[2] = { zero, idx };
            LLVMValueRef ptr = LLVMBuildInBoundsGEP2(builder, gTy, globals_arr, idxs, 2, "gptr");
            push(ptr);
          }
          break;
        }
        // LOAD_AT and STORE_AT
        case S_RV: {
          LLVMValueRef ptr = pop();
          if (ptr) {
            LLVMValueRef val = LLVMBuildLoad2(builder, LLVMInt32Type(), ptr, "ldat");
            push(val);
          }
          break;
        }
        case S_STIND: {
          LLVMValueRef ptr = pop();
          LLVMValueRef val = pop();
          if (ptr && val) (void)LLVMBuildStore(builder, val, ptr);
          break;
        }
        // Byte ops on pointers
        case S_GETBYTE: {
          LLVMValueRef ptr = pop();
          if (ptr) {
            LLVMValueRef b = LLVMBuildLoad2(builder, LLVMInt8Type(), LLVMBuildPointerCast(builder, ptr, LLVMPointerType(LLVMInt8Type(), 0), "p8"), "ldb");
            LLVMValueRef z = LLVMBuildZExt(builder, b, LLVMInt32Type(), "zext");
            push(z);
          }
          break;
        }
        case S_PUTBYTE: {
          LLVMValueRef ptr = pop();
          LLVMValueRef val = pop();
          if (ptr && val) {
            LLVMValueRef t = LLVMBuildTrunc(builder, val, LLVMInt8Type(), "trb");
            (void)LLVMBuildStore(builder, t, LLVMBuildPointerCast(builder, ptr, LLVMPointerType(LLVMInt8Type(), 0), "p8"));
          }
          break;
        }
        // Loads/Stores by index with locals/globals arrays
        case S_LP: // fallthrough
        case S_LL: {
          LLVMValueRef idx = pop();
          if (idx) {
            LLVMValueRef gep = LLVMBuildInBoundsGEP2(builder, LLVMInt32Type(), locals_arr, &idx, 1, "lptr");
            LLVMValueRef val = LLVMBuildLoad2(builder, LLVMInt32Type(), gep, "ldl");
            push(val);
          }
          break;
        }
        case S_LG: {
          LLVMValueRef idx = pop();
          if (idx) {
            LLVMTypeRef gTy = LLVMArrayType(LLVMInt32Type(), 1024);
            LLVMValueRef zero = LLVMConstInt(LLVMInt32Type(), 0, 0);
            LLVMValueRef idxs[2] = { zero, idx };
            LLVMValueRef gep = LLVMBuildInBoundsGEP2(builder, gTy, globals_arr, idxs, 2, "gptr");
            LLVMValueRef val = LLVMBuildLoad2(builder, LLVMInt32Type(), gep, "ldg");
            push(val);
          }
          break;
        }
        case S_SP: // fallthrough
        case S_SL: {
          LLVMValueRef idx = pop();
          LLVMValueRef val = pop();
          if (idx && val) {
            LLVMValueRef gep = LLVMBuildInBoundsGEP2(builder, LLVMInt32Type(), locals_arr, &idx, 1, "lptr");
            (void)LLVMBuildStore(builder, val, gep);
          }
          break;
        }
        case S_SG: {
          LLVMValueRef idx = pop();
          LLVMValueRef val = pop();
          if (idx && val) {
            LLVMTypeRef gTy = LLVMArrayType(LLVMInt32Type(), 1024);
            LLVMValueRef zero = LLVMConstInt(LLVMInt32Type(), 0, 0);
            LLVMValueRef idxs[2] = { zero, idx };
            LLVMValueRef gep = LLVMBuildInBoundsGEP2(builder, gTy, globals_arr, idxs, 2, "gptr");
            (void)LLVMBuildStore(builder, val, gep);
          }
          break;
        }
        // Loads and stores rely on index/value on stack: for loads, top is index; for stores, stack has (value, index)
        case S_LP: // fallthrough
        case S_LL: {
          LLVMValueRef idx = pop();
          if (idx) {
            LLVMValueRef gep = LLVMBuildInBoundsGEP2(builder, LLVMInt32Type(), locals_arr, &idx, 1, "lptr");
            LLVMValueRef val = LLVMBuildLoad2(builder, LLVMInt32Type(), gep, "ldl");
            push(val);
          }
          break;
        }
        case S_LG: {
          LLVMValueRef idx = pop();
          if (idx) {
            LLVMTypeRef arrT = LLVMArrayType(LLVMInt32Type(), 1024);
            LLVMValueRef zero = LLVMConstInt(LLVMInt32Type(), 0, 0);
            LLVMValueRef idxs[2] = { zero, idx };
            LLVMValueRef gep = LLVMBuildInBoundsGEP2(builder, arrT, globals_arr, idxs, 2, "gptr");
            LLVMValueRef val = LLVMBuildLoad2(builder, LLVMInt32Type(), gep, "ldg");
            push(val);
          }
          break;
        }
        case S_SP: // fallthrough
        case S_SL: {
          LLVMValueRef idx = pop();
          LLVMValueRef val = pop();
          if (idx && val) {
            LLVMValueRef gep = LLVMBuildInBoundsGEP2(builder, LLVMInt32Type(), locals_arr, &idx, 1, "lptr");
            (void)LLVMBuildStore(builder, val, gep);
          }
          break;
        }
        case S_SG: {
          LLVMValueRef idx = pop();
          LLVMValueRef val = pop();
          if (idx && val) {
            LLVMTypeRef arrT = LLVMArrayType(LLVMInt32Type(), 1024);
            LLVMValueRef zero = LLVMConstInt(LLVMInt32Type(), 0, 0);
            LLVMValueRef idxs[2] = { zero, idx };
            LLVMValueRef gep = LLVMBuildInBoundsGEP2(builder, arrT, globals_arr, idxs, 2, "gptr");
            (void)LLVMBuildStore(builder, val, gep);
          }
          break;
        }
        case S_LN: {
          int n = (inst.arg_count > 0) ? inst.args[0] : 0;
          push(LLVMConstInt(LLVMInt32Type(), (unsigned long long)n, 1));
          break;
        }
        case S_TRUE:
          push(LLVMConstInt(LLVMInt32Type(), 1, 0));
          break;
        case S_FALSE:
          push(LLVMConstInt(LLVMInt32Type(), 0, 0));
          break;
        case S_PLUS: {
          LLVMValueRef b = pop();
          LLVMValueRef a = pop();
          if (a && b) push(LLVMBuildAdd(builder, a, b, "addtmp"));
          break;
        }
        case S_MINUS: {
          LLVMValueRef b = pop();
          LLVMValueRef a = pop();
          if (a && b) push(LLVMBuildSub(builder, a, b, "subtmp"));
          break;
        }
        case S_MULT: {
          LLVMValueRef b = pop();
          LLVMValueRef a = pop();
          if (a && b) push(LLVMBuildMul(builder, a, b, "multmp"));
          break;
        }
        case S_NE: {
          LLVMValueRef b = pop();
          LLVMValueRef a = pop();
          if (a && b) push(LLVMBuildZExt(builder, LLVMBuildICmp(builder, LLVMIntNE, a, b, "cmptmp"), LLVMInt32Type(), "ext"));
          break;
        }
        case S_LOGAND: {
          LLVMValueRef b = pop();
          LLVMValueRef a = pop();
          if (a && b) {
            // Treat non-zero as true; compute (a!=0 && b!=0)
            auto a1 = LLVMBuildICmp(builder, LLVMIntNE, a, LLVMConstInt(LLVMInt32Type(), 0, 0), "a1");
            auto b1 = LLVMBuildICmp(builder, LLVMIntNE, b, LLVMConstInt(LLVMInt32Type(), 0, 0), "b1");
            auto c1 = LLVMBuildAnd(builder, a1, b1, "land");
            push(LLVMBuildZExt(builder, c1, LLVMInt32Type(), "ext"));
          }
          break;
        }
        case S_LOGOR: {
          LLVMValueRef b = pop();
          LLVMValueRef a = pop();
          if (a && b) {
            auto a1 = LLVMBuildICmp(builder, LLVMIntNE, a, LLVMConstInt(LLVMInt32Type(), 0, 0), "a1");
            auto b1 = LLVMBuildICmp(builder, LLVMIntNE, b, LLVMConstInt(LLVMInt32Type(), 0, 0), "b1");
            auto c1 = LLVMBuildOr(builder, a1, b1, "lor");
            push(LLVMBuildZExt(builder, c1, LLVMInt32Type(), "ext"));
          }
          break;
        }
        case S_LSHIFT: {
          LLVMValueRef b = pop();
          LLVMValueRef a = pop();
          if (a && b) push(LLVMBuildShl(builder, a, b, "shltmp"));
          break;
        }
        case S_RSHIFT: {
          LLVMValueRef b = pop();
          LLVMValueRef a = pop();
          if (a && b) push(LLVMBuildAShr(builder, a, b, "shrtmp"));
          break;
        }
        case S_NEG: {
          LLVMValueRef a = pop();
          if (a) push(LLVMBuildNeg(builder, a, "negtmp"));
          break;
        }
        case S_NOT: {
          LLVMValueRef a = pop();
          if (a) {
            auto iszero = LLVMBuildICmp(builder, LLVMIntEQ, a, LLVMConstInt(LLVMInt32Type(), 0, 0), "iszero");
            push(LLVMBuildZExt(builder, iszero, LLVMInt32Type(), "ext"));
          }
          break;
        }
        case S_STIND: {
          // Provisional: treat as store to locals[index]
          LLVMValueRef idx = pop();
          LLVMValueRef val = pop();
          if (idx && val) {
            LLVMValueRef gep = LLVMBuildInBoundsGEP2(builder, LLVMInt32Type(), locals_arr, &idx, 1, "lptr");
            (void)LLVMBuildStore(builder, val, gep);
          }
          break;
        }
        case S_EQ: {
          LLVMValueRef b = pop();
          LLVMValueRef a = pop();
          if (a && b) push(LLVMBuildZExt(builder, LLVMBuildICmp(builder, LLVMIntEQ, a, b, "cmptmp"), LLVMInt32Type(), "ext"));
          break;
        }
        case S_LS: {
          LLVMValueRef b = pop();
          LLVMValueRef a = pop();
          if (a && b) push(LLVMBuildZExt(builder, LLVMBuildICmp(builder, LLVMIntSLT, a, b, "cmptmp"), LLVMInt32Type(), "ext"));
          break;
        }
        case S_GR: {
          LLVMValueRef b = pop();
          LLVMValueRef a = pop();
          if (a && b) push(LLVMBuildZExt(builder, LLVMBuildICmp(builder, LLVMIntSGT, a, b, "cmptmp"), LLVMInt32Type(), "ext"));
          break;
        }
        case S_LE: {
          LLVMValueRef b = pop();
          LLVMValueRef a = pop();
          if (a && b) push(LLVMBuildZExt(builder, LLVMBuildICmp(builder, LLVMIntSLE, a, b, "cmptmp"), LLVMInt32Type(), "ext"));
          break;
        }
        case S_GE: {
          LLVMValueRef b = pop();
          LLVMValueRef a = pop();
          if (a && b) push(LLVMBuildZExt(builder, LLVMBuildICmp(builder, LLVMIntSGE, a, b, "cmptmp"), LLVMInt32Type(), "ext"));
          break;
        }
        case S_JUMP: {
          int tgt = (inst.arg_count > 0) ? inst.args[0] : -1;
          if (tgt >= 0) {
            LLVMBasicBlockRef bb;
            auto it = label_blocks.find(tgt);
            if (it == label_blocks.end()) {
              bb = LLVMAppendBasicBlock(func, (std::string("L") + std::to_string(tgt)).c_str());
              label_blocks[tgt] = bb;
            } else { bb = it->second; }
            LLVMBuildBr(builder, bb);
            // Start a new fallthrough block to continue building
            LLVMBasicBlockRef cont = LLVMAppendBasicBlock(func, "cont");
            LLVMPositionBuilderAtEnd(builder, cont);
          }
          break;
        }
        case S_JT:
        case S_JF: {
          int tgt = (inst.arg_count > 0) ? inst.args[0] : -1;
          LLVMValueRef cond = pop();
          if (cond && tgt >= 0) {
            // Convert i32 to i1 by comparing != 0
            LLVMValueRef istrue = LLVMBuildICmp(builder, LLVMIntNE, cond, LLVMConstInt(LLVMInt32Type(), 0, 0), "istrue");
            if (inst.op == S_JF) {
              // flip for jump-if-false
              istrue = LLVMBuildNot(builder, istrue, "isfalse");
            }
            LLVMBasicBlockRef bb_tgt;
            auto it = label_blocks.find(tgt);
            if (it == label_blocks.end()) {
              bb_tgt = LLVMAppendBasicBlock(func, (std::string("L") + std::to_string(tgt)).c_str());
              label_blocks[tgt] = bb_tgt;
            } else { bb_tgt = it->second; }
            LLVMBasicBlockRef bb_cont = LLVMAppendBasicBlock(func, "cont");
            LLVMBuildCondBr(builder, istrue, bb_tgt, bb_cont);
            LLVMPositionBuilderAtEnd(builder, bb_cont);
          }
          break;
        }
        default:
          // Unhandled opcode: no-op for now
          break;
      }
      // Debug stack effect check for simple cases
      {
        int delta = 0; if (expected_delta_known(inst.op, delta)) {
          long long expect = (long long)before + delta;
          if ((long long)vstack.size() != expect) {
            // Mismatch: try to keep going but this indicates a mapping bug
            // In a more strict mode, we could emit a trap or diagnostic
          }
        }
      }
    }
    ocode_reader_destroy(rdr);
  } else {
    // Fallback to legacy placeholder
    translate(stdin);
  }

  finish_module();
  char *ir = LLVMPrintModuleToString(module);
  fputs(ir, stdout);
  LLVMDisposeMessage(ir);
  LLVMDisposeModule(module);
  return 0;
}
