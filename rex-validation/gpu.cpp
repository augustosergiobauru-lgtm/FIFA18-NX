#include <switch.h>
#include <deko3d.h>
#include <cstdint>
extern "C" unsigned long long sdk_checks(unsigned long long);

int main() {
    auto failed = sdk_checks(0x123456789abcdef0ULL) | sdk_checks(0xffffffffffffffffULL);
    padConfigureInput(1, HidNpadStyleSet_NpadStandard);
    PadState pad;
    padInitializeDefault(&pad);
    DkDeviceMaker dm;
    dkDeviceMakerDefaults(&dm);
    DkDevice dev = dkDeviceCreate(&dm);
    if (!dev) return 1;
    DkQueueMaker qm;
    dkQueueMakerDefaults(&qm, dev);
    qm.flags = DkQueueFlags_Graphics;
    DkQueue queue = dkQueueCreate(&qm);
    DkImageLayoutMaker lm;
    dkImageLayoutMakerDefaults(&lm, dev);
    lm.flags = DkImageFlags_UsageRender | DkImageFlags_UsagePresent;
    lm.format = DkImageFormat_RGBA8_Unorm;
    lm.dimensions[0] = 1280; lm.dimensions[1] = 720;
    DkImageLayout layout;
    dkImageLayoutInitialize(&layout,&lm);
    auto size = dkImageLayoutGetSize(&layout);
    auto align = dkImageLayoutGetAlignment(&layout);
    uint32_t stride = (size + align - 1) & ~(uint64_t(align)-1);
    DkMemBlockMaker mm;
    dkMemBlockMakerDefaults(&mm,dev,(2*stride+DK_MEMBLOCK_ALIGNMENT-1)&~(DK_MEMBLOCK_ALIGNMENT-1));
    mm.flags = DkMemBlockFlags_GpuCached | DkMemBlockFlags_Image;
    auto imageMem = dkMemBlockCreate(&mm);
    DkImage imgs[2];
    for (unsigned i=0;i<2;i++) dkImageInitialize(&imgs[i],&layout,imageMem,i*stride);
    const DkImage* images[] = {&imgs[0],&imgs[1]};
    DkSwapchainMaker sm;
    dkSwapchainMakerDefaults(&sm,dev,nwindowGetDefault(),images,2);
    auto swap = dkSwapchainCreate(&sm);
    dkMemBlockMakerDefaults(&mm,dev,0x10000);
    auto cmdMem = dkMemBlockCreate(&mm);
    DkCmdBufMaker cm;
    dkCmdBufMakerDefaults(&cm,dev);
    auto cmd = dkCmdBufCreate(&cm);
    bool alternate = false;
    while(appletMainLoop()) {
        padUpdate(&pad);
        auto pressed = padGetButtonsDown(&pad);
        if (pressed & HidNpadButton_Plus) break;
        if (pressed & HidNpadButton_A) alternate = !alternate;
        int slot = dkQueueAcquireImage(queue,swap);
        if(slot<0 || slot>=2) break;
        dkCmdBufClear(cmd);
        dkCmdBufAddMemory(cmd,cmdMem,0,0x10000);
        DkImageView view;
        dkImageViewDefaults(&view,&imgs[slot]);
        const DkImageView* targets[] = {&view};
        dkCmdBufBindRenderTargets(cmd,targets,1,nullptr);
        DkScissor scissor{0,0,1280,720};
        dkCmdBufSetScissors(cmd,0,&scissor,1);
        if(failed) dkCmdBufClearColorFloat(cmd,0,15,0.85f,0.05f,0.05f,1);
        else if(alternate) dkCmdBufClearColorFloat(cmd,0,15,0.05f,0.2f,0.9f,1);
        else dkCmdBufClearColorFloat(cmd,0,15,0.05f,0.8f,0.15f,1);
        dkQueueSubmitCommands(queue,dkCmdBufFinishList(cmd));
        dkQueuePresentImage(queue,swap,slot);
        dkQueueWaitIdle(queue);
        if(dkQueueIsInErrorState(queue)) break;
    }
    dkQueueWaitIdle(queue);
    dkCmdBufDestroy(cmd);
    dkMemBlockDestroy(cmdMem);
    dkSwapchainDestroy(swap);
    dkMemBlockDestroy(imageMem);
    dkQueueDestroy(queue);
    dkDeviceDestroy(dev);
    return 0;
}
