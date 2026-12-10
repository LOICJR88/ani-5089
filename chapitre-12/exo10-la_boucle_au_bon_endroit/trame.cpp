sceneUpdates = 0; 

if (frameState.shouldRender && haveViews && rMain->BeginFrame()) {
	NkICommandBuffer *cmd = rMain->GetCmd();

	animTime += pasScene;
	++sceneUpdates;

	for (uint32 e = 0; e < nkxr::NK_XR_EYE_COUNT; ++e) {
		eyeSwapchains[e]->AcquireImage(imageIndex);
		NkRenderer *r = rEye[e];
		sctx.camera = CameraFromXrView(views[e], worldOffset); 
		sctx.time = animTime;                                 
		r3d->BeginScene(sctx);
		SubmitScene(r3d, r->GetMeshSystem(), animTime, selectState.current);
		graph->Execute(cmd);
		eyeSwapchains[e]->ReleaseImage();
	}
}

// VERSION FAUTIVE en commentaire car toute la trame est dans la boucle des yeux, mise a jour de la scene comprise.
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
