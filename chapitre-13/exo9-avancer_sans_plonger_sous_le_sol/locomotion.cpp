// Locomotion au manche : un DECALAGE DE MONDE, jamais une ecriture de pose.
// Le suivi de la tete reste la verite ; on deplace la scene sous lui.

NkVec3f worldOffset(0.f, 0.f, 0.f);

// Pas de temps borne : une pause du debogueur ou un chargement ne doit pas
// teleporter l'utilisateur.
float32 locoDt = float32(locoChrono.Reset().seconds);
if (locoDt < 0.f || locoDt > 0.25f) {
    locoDt = 1.f / 36.f;
}

// ---- VERSION FAUTIVE (ce que donne la version naturelle) -------------------
// const NkVec3f avant  = nkxr::NkXrForward(views[0].orientation);
// const NkVec3f droite = NkVec3f(-avant.z, 0.f, avant.x);
// worldOffset = worldOffset + (avant * stick.y + droite * stick.x) * (2.5f * locoDt);
// Elle fait quatre fautes : elle plonge quand on regarde en bas, elle monte quand
// on regarde en haut, elle roule si la tete est inclinee, et elle ne se protege
// pas du regard vertical. (regard-bas.png : la camera est passee sous le sol.)

// ---- VERSION CORRIGEE -------------------------------------------------------
nkxr::NkXrActionStateVec2 moveState;
if (xrSession->GetActionStateVec2(actMove, moveState) && moveState.active && haveViews) {
    // 1) Aplatissement : on met la composante verticale a zero.
    NkVec3f flatForward = nkxr::NkXrForward(views[0].orientation);
    flatForward.y = 0.f;

    // 2) Garde-fou : regard presque vertical => deplacement inoperant.
    const float32 forwardLen = flatForward.Len();
    if (forwardLen > 1e-4f) {
        // 3) Renormalisation : on retrouve la longueur 1.
        flatForward = flatForward * (1.f / forwardLen);

        // 4) La droite par un quart de tour dans le plan horizontal.
        const NkVec3f flatRight(-flatForward.z, 0.f, flatForward.x);

        worldOffset = worldOffset +
                      (flatForward * moveState.current.y + flatRight * moveState.current.x) * (2.5f * locoDt);
    }
}

// ---- LE DECALAGE S'APPLIQUE A TOUT CE QUI EST ANCRE DANS LE MONDE ----------
// la camera de chaque oeil :
//     sctx.camera = CameraFromXrView(views[e], worldOffset);
// la main visee :
//     const NkVec3f handPos = aimPose.position + worldOffset;
// les articulations des vraies mains :
//     const NkVec3f jointPos = joint.position + worldOffset;
// Un decalage applique a la seule camera laisserait les mains ou le monde etait.