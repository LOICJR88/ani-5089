NkVec3f worldOffset(0.f, 0.f, 0.f);

float32 locoDt = float32(locoChrono.Reset().seconds);
if (locoDt < 0.f || locoDt > 0.25f) {
    locoDt = 1.f / 36.f;
}

// const NkVec3f avant  = nkxr::NkXrForward(views[0].orientation);
// const NkVec3f droite = NkVec3f(-avant.z, 0.f, avant.x);
// worldOffset = worldOffset + (avant * stick.y + droite * stick.x) * (2.5f * locoDt);
// Elle fait quatre fautes : elle plonge quand on regarde en bas, elle monte quand
// on regarde en haut, elle roule si la tete est inclinee, et elle ne se protege
// pas du regard vertical. (regard-bas.png : la camera est passee sous le sol.)

nkxr::NkXrActionStateVec2 moveState;
if (xrSession->GetActionStateVec2(actMove, moveState) && moveState.active && haveViews) {
    NkVec3f flatForward = nkxr::NkXrForward(views[0].orientation);
    flatForward.y = 0.f;

    const float32 forwardLen = flatForward.Len();
    if (forwardLen > 1e-4f) {
        flatForward = flatForward * (1.f / forwardLen);

        const NkVec3f flatRight(-flatForward.z, 0.f, flatForward.x);

        worldOffset = worldOffset +
                      (flatForward * moveState.current.y + flatRight * moveState.current.x) * (2.5f * locoDt);
    }
}

//     sctx.camera = CameraFromXrView(views[e], worldOffset);
//     const NkVec3f handPos = aimPose.position + worldOffset;
//     const NkVec3f jointPos = joint.position + worldOffset;
