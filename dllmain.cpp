// dllmain.cpp : Defines the entry point for the DLL application.
#include <Spore\BasicIncludes.h>

bool preserveParent = true;

class PreserveParent 
	: public ArgScript::ICommand
{
public:
	PreserveParent();
	~PreserveParent();

	// Called when the cheat is invoked
	void ParseLine(const ArgScript::Line& line) override;
	
	// Returns a string containing the description. If mode != DescriptionMode::Basic, return a more elaborated description
	const char* GetDescription(ArgScript::DescriptionMode mode) const override;
};

PreserveParent::PreserveParent()
{
}

PreserveParent::~PreserveParent()
{
}

void PreserveParent::ParseLine(const ArgScript::Line& line)
{
	// This method is called when your cheat is invoked.
	auto args = line.GetArguments(1);
	if (!args) return;
	if (_stricmp(args[0], "on") == 0) preserveParent = true;
	if (_stricmp(args[0], "off") == 0) preserveParent = false;
}

const char* PreserveParent::GetDescription(ArgScript::DescriptionMode mode) const
{
	if (mode == ArgScript::DescriptionMode::Basic) {
		return "Preserves any part's original parent when moving it with Ctrl or Shift, across all editors. Default is on, for vanilla mode turn it off";
	}
	else {
		return "PreserveParent on or PreserveParent off";
	}
}

void Initialize()
{
	// This method is executed when the game starts, before the user interface is shown
	// Here you can do things such as:
	//  - Add new cheats
	//  - Add new simulator classes
	//  - Add new game modes
	//  - Add new space tools
	//  - Change materials

	CheatManager.AddCheat("PreserveParent", new PreserveParent());
}

void Dispose()
{
	// This method is called when the game is closing
}

static_detour(NoDisownDetour, bool(Editors::EditorRigblock*, Editors::EditorRigblock*)) {
	bool detoured(Editors::EditorRigblock* part, Editors::EditorRigblock* parent) {
		if (preserveParent) return true;
		return original_function(part, parent);
	}
};

void AttachDetours()
{
	NoDisownDetour::attach(Address(0x490770));
}


// Generally, you don't need to touch any code here
BOOL APIENTRY DllMain( HMODULE hModule,
                       DWORD  ul_reason_for_call,
                       LPVOID lpReserved
					 )
{
	switch (ul_reason_for_call)
	{
	case DLL_PROCESS_ATTACH:
		ModAPI::AddPostInitFunction(Initialize);
		ModAPI::AddDisposeFunction(Dispose);

		PrepareDetours(hModule);
		AttachDetours();
		CommitDetours();
		break;

	case DLL_PROCESS_DETACH:
	case DLL_THREAD_ATTACH:
	case DLL_THREAD_DETACH:
		break;
	}
	return TRUE;
}