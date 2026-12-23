#include <rex/ppc/context.h>

template<class T> static inline void observe(T& x) { asm volatile("" : "+m"(x)); }

extern "C" unsigned long long sdk_checks(unsigned long long seed) {
    unsigned long long fail = 0;
    PPCContext ctx{};
    ctx.r3.u64 = seed;
    ctx.r31.u64 = seed ^ 0x123456789abcdef0ULL;
    ctx.lr = seed + 4; observe(ctx);
    if (ctx.r3.u64 != seed || ctx.r31.u64 != (seed ^ 0x123456789abcdef0ULL) || ctx.lr != seed + 4) fail |= 1;
    ctx.cr0.set_raw(seed & 15); observe(ctx.cr0);
    if (ctx.cr0.raw() != (seed & 15)) fail |= 2;
    ctx.xer.so = 1;
    ctx.cr0.compare<int>(-2, 3, ctx.xer); observe(ctx.cr0);
    if (ctx.cr0.raw() != 9) fail |= 4;
    ctx.cr0.compare(2.0, 2.0); observe(ctx.cr0);
    if (ctx.cr0.raw() != 2) fail |= 8;
    rex::be_u32 words[2]{};
    words[0] = static_cast<uint32_t>(seed); observe(words);
    auto bytes = reinterpret_cast<const unsigned char*>(words);
    if (bytes[0] != ((seed >> 24) & 255) || bytes[3] != (seed & 255) || uint32_t(words[0]) != uint32_t(seed)) fail |= 16;
    rex::be_u64 wide{};
    wide = seed; observe(wide);
    auto wb = reinterpret_cast<const unsigned char*>(&wide);
    if (wb[0] != (seed >> 56) || wb[7] != (seed & 255) || uint64_t(wide) != seed) fail |= 32;
    rex::MappedPtr<rex::be_u32> ptr(words, 0x1000);
    words[1] = 77; observe(words);
    auto next = ptr + 1;
    if (next.guest_address() != 0x1004 || next.value() != 77 || ptr.value() != uint32_t(seed)) fail |= 64;
    rex::ppc::VRegister v{};
    auto a = simde_mm_set1_epi32(static_cast<int32_t>(seed & 65535));
    auto b = simde_mm_set_epi32(4,3,2,1);
    simde_mm_storeu_si128(reinterpret_cast<simde__m128i*>(&v), simde_mm_add_epi32(a,b)); observe(v);
    for (unsigned i=0;i<4;i++) if (v.u32[i] != ((seed & 65535)+i+1)) fail |= 128;
    ctx.cr6.setFromMask(simde_mm_cmpeq_epi32(a,a), 0xffff); observe(ctx.cr6);
    if (ctx.cr6.raw() != 8) fail |= 256;
    ctx.cr6.setFromMask(simde_mm_cmpeq_epi32(a, simde_mm_add_epi32(a,b)), 0xffff); observe(ctx.cr6);
    if (ctx.cr6.raw() != 2) fail |= 512;
    auto sat = simde_mm_adds_epu8(simde_mm_set1_epi8(250),simde_mm_set1_epi8(12));
    simde_mm_storeu_si128(reinterpret_cast<simde__m128i*>(&v),sat); observe(v);
    for (unsigned i=0;i<16;i++) if(v.u8[i]!=255) fail |= 1024;
    return fail;
}
