#include "root.h"
#include "window.h"
#include "transform.h"
#include "input.h"

enum Schedule { EntryFlow, UpdateFlow, ExitFlow};
int main() {
	roj::Root root;

	root.preflow<EntryFlow>().connect<roj::windowEntry>();
	root.postflow<ExitFlow>().connect<roj::windowExit>();

	root.preflow<UpdateFlow>().connect<roj::windowPreUpdate>();
	root.postflow<UpdateFlow>().connect<roj::windowPostUpdate>();

	root.postflow<EntryFlow>().connect<roj::Transform::propagate>();
	root.system<UpdateFlow, roj::Transform::propagate>();

	root.build();

	auto& winCtx = root.context<roj::WindowContext>();
	winCtx.size = { 800, 600 };
	winCtx.title = "My Window";
	
	root.launch<EntryFlow>();
	while (winCtx.alive()) {
		root.launch<UpdateFlow>();

	}
	root.launch<ExitFlow>();

}