// trame.cpp
// Boucle de trame de NKXRDemo (Applications/NKXRDemo/src/NKXRDemo/main.cpp) :
// la version correcte (active) et la version fautive (en commentaire).
// C'est un extrait : il se compile avec le moteur, pas seul.
//
// Ce qui depend de l'oeil : la camera (vue et projection), la cible de rendu,
// la soumission des ordres. Ce qui n'en depend pas : la mise a jour de la scene,
// c'est-a-dire l'avance du temps d'animation (le cube tourne de animTime * 0.8).
//
// Dans la demo, les deux versions se choisissent sans recompiler :
// NK_XR_BOUCLE_FAUTIVE=1 donne la version fautive, 0 (defaut) la version correcte.
// Le compteur sceneUpdates compte les mises a jour de la scene par trame.

// ---------------------------------------------------------------------------
// VERSION CORRECTE : la scene est mise a jour UNE fois par trame, avant les yeux.
// ---------------------------------------------------------------------------
sceneUpdates = 0; // remis a zero a chaque trame

if (frameState.shouldRender && haveViews && rMain->BeginFrame()) {
	NkICommandBuffer *cmd = rMain->GetCmd();

	// Une seule mise a jour de la scene par trame : scene : 1.
	animTime += pasScene;
	++sceneUpdates;

	// La boucle des yeux ne contient que ce qui depend du point de vue.
	for (uint32 e = 0; e < nkxr::NK_XR_EYE_COUNT; ++e) {
		eyeSwapchains[e]->AcquireImage(imageIndex);
		NkRenderer *r = rEye[e];
		sctx.camera = CameraFromXrView(views[e], worldOffset); // depend de l'oeil
		sctx.time = animTime;                                  // meme temps pour les deux yeux
		r3d->BeginScene(sctx);
		SubmitScene(r3d, r->GetMeshSystem(), animTime, selectState.current);
		graph->Execute(cmd);
		eyeSwapchains[e]->ReleaseImage();
	}
}

// ---------------------------------------------------------------------------
// VERSION FAUTIVE (en commentaire) : toute la trame est dans la boucle des yeux,
// mise a jour de la scene comprise.
// ---------------------------------------------------------------------------
// sceneUpdates = 0;
//
// if (frameState.shouldRender && haveViews && rMain->BeginFrame()) {
// 	NkICommandBuffer *cmd = rMain->GetCmd();
//
// 	for (uint32 e = 0; e < nkxr::NK_XR_EYE_COUNT; ++e) {
// 		eyeSwapchains[e]->AcquireImage(imageIndex);
// 		NkRenderer *r = rEye[e];
//
// 		// FAUTE : la mise a jour de la scene est dans la boucle des yeux,
// 		// donc le temps avance deux fois par trame : scene : 2,
// 		// et le cube tourne deux fois trop vite.
// 		animTime += pasScene;
// 		++sceneUpdates;
//
// 		sctx.camera = CameraFromXrView(views[e], worldOffset);
// 		sctx.time = animTime;
// 		r3d->BeginScene(sctx);
// 		SubmitScene(r3d, r->GetMeshSystem(), animTime, selectState.current);
// 		graph->Execute(cmd);
// 		eyeSwapchains[e]->ReleaseImage();
// 	}
// }