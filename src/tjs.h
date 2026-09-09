
/*
 * QuickJS libuv bindings
 *
 * Copyright (c) 2019-present Saúl Ibarra Corretgé <s@saghul.net>
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL
 * THE AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 * THE SOFTWARE.
 */

#ifndef TJS_H
#define TJS_H

#include <quickjs.h>

typedef struct TJSRuntime TJSRuntime;

/* Forward-declared rather than including uv.h: an embedder that does not touch
   the loop should not have libuv on its include path to use this header. */
struct uv_loop_s;

typedef struct TJSRunOptions {
    int mem_limit;
    size_t stack_size;
    /* Optional entrypoint bytecode, as produced by tjsc. When entry is NULL the
       built-in CLI entrypoint runs, so existing embedders are unaffected. Lets an
       embedder ship its own entrypoint without patching the runtime. */
    const uint8_t *entry;
    size_t entry_size;
} TJSRunOptions;

void TJS_DefaultOptions(TJSRunOptions *options);
TJSRuntime *TJS_NewRuntime(void);
TJSRuntime *TJS_NewRuntimeOptions(TJSRunOptions *options);
void TJS_FreeRuntime(TJSRuntime *qrt);
void TJS_Initialize(int argc, char **argv);
JSContext *TJS_GetJSContext(TJSRuntime *qrt);
TJSRuntime *TJS_GetRuntime(JSContext *ctx);
struct uv_loop_s *TJS_GetLoop(TJSRuntime *qrt);
int TJS_Run(TJSRuntime *qrt);
void TJS_Stop(TJSRuntime *qrt);

#endif
