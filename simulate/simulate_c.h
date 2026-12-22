#ifndef MUJOCO_SIMULATE_SIMULATE_C_H_
#define MUJOCO_SIMULATE_SIMULATE_C_H_

#include <mujoco/mujoco.h>

// The C interface stays visible when the build hides all other names.
#if defined(_WIN32)
#define MJSIMULATE_C_API
#else
#define MJSIMULATE_C_API __attribute__((visibility("default")))
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef struct mujoco_Simulate mujoco_Simulate;

// Creates a passive viewer. The arguments must outlive it. The create, RenderInit, RenderStep and
// destroy functions must run on one thread.
MJSIMULATE_C_API mujoco_Simulate* mujoco_cSimulate_create(
    mjvCamera* cam,
    mjvOption* opt,
    mjvPerturb* pert,
    mjvScene* user_scn
);

// Prepares the renderer. Call it once, before the first RenderStep.
MJSIMULATE_C_API void mujoco_cSimulate_RenderInit(mujoco_Simulate* sim);

// Loads a model. Blocks until RenderStep, on another thread, loads it or the viewer closes.
// The model and the data must stay valid until another Load replaces them or destroy returns.
MJSIMULATE_C_API void mujoco_cSimulate_Load(
    mujoco_Simulate* sim,
    mjModel* m,
    mjData* d,
    const char* displayed_filename
);

// Renders one frame. Returns 0 when the viewer closes, which also releases a blocked Load.
MJSIMULATE_C_API int mujoco_cSimulate_RenderStep(mujoco_Simulate* sim);

// Copies the state between the viewer and the loaded data. Safe on any thread.
MJSIMULATE_C_API void mujoco_cSimulate_Sync(mujoco_Simulate* sim, int state_only);

// Asks the viewer to close. Safe on any thread.
MJSIMULATE_C_API void mujoco_cSimulate_ExitRequest(mujoco_Simulate* sim);

// Destroys the viewer. No other call may be active.
MJSIMULATE_C_API void mujoco_cSimulate_destroy(mujoco_Simulate* sim);

#ifdef __cplusplus
}
#endif

#endif  // MUJOCO_SIMULATE_SIMULATE_C_H_
