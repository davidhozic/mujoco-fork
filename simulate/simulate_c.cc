#include "simulate_c.h"
#include "simulate.h"
#include "glfw_adapter.h"
#include <memory>

extern "C" mujoco_Simulate* mujoco_cSimulate_create(
    mjvCamera* cam,
    mjvOption* opt,
    mjvPerturb* pert,
    mjvScene* user_scn
) {
    auto adapter = std::make_unique<mujoco::GlfwAdapter>();
    // cast to mujoco_Simulate* for the C API
    auto sim = new mujoco::Simulate(std::move(adapter), cam, opt, pert, true);
    sim->user_scn = user_scn;
    return reinterpret_cast<mujoco_Simulate*>(sim);
}

extern "C" void mujoco_cSimulate_RenderInit(mujoco_Simulate* sim_c) {
    auto sim = reinterpret_cast<mujoco::Simulate*>(sim_c);
    sim->RenderInit();
}

extern "C" void mujoco_cSimulate_Load(
    mujoco_Simulate* sim_c,
    mjModel* m,
    mjData* d,
    const char* displayed_filename
) {
    auto sim = reinterpret_cast<mujoco::Simulate*>(sim_c);
    sim->Load(m, d, displayed_filename);
}

extern "C" int mujoco_cSimulate_RenderStep(mujoco_Simulate* sim_c) {
    auto sim = reinterpret_cast<mujoco::Simulate*>(sim_c);
    if (sim->exitrequest.load() || sim->platform_ui->ShouldCloseWindow()) {
        // No later frame serves a pending Load(), so release it.
        mujoco_cSimulate_ExitRequest(sim_c);
        return 0;
    }
    sim->RenderFrame();
    return 1;
}

extern "C" void mujoco_cSimulate_Sync(mujoco_Simulate* sim_c, int state_only) {
    auto sim = reinterpret_cast<mujoco::Simulate*>(sim_c);
    sim->Sync(state_only != 0);
}

extern "C" void mujoco_cSimulate_ExitRequest(mujoco_Simulate* sim_c) {
    auto sim = reinterpret_cast<mujoco::Simulate*>(sim_c);
    {
        // Without the lock, Load() can miss the notification between its check and its wait.
        const mujoco::MutexLock lock(sim->mtx);
        sim->exitrequest.store(1);
    }
    sim->cond_loadrequest.notify_all();
}

extern "C" void mujoco_cSimulate_destroy(mujoco_Simulate* sim_c) {
    auto sim = reinterpret_cast<mujoco::Simulate*>(sim_c);
    delete sim;
}
