import unreal


BLUEPRINT_DIR = "/Game/Blueprints"

BLUEPRINTS = [
    ("BP_CPCharacter", "/Script/CoursePrototype.CPCharacter"),
    ("BP_CPNPC", "/Script/CoursePrototype.CPNPCCharacter"),
    ("BP_CPMeleeEnemy", "/Script/CoursePrototype.CPMeleeEnemyCharacter"),
    ("BP_CPRangedEnemy", "/Script/CoursePrototype.CPRangedEnemyCharacter"),
    ("BP_CPBossEnemy", "/Script/CoursePrototype.CPBossEnemyCharacter"),
]


def ensure_directory(path):
    if not unreal.EditorAssetLibrary.does_directory_exist(path):
        unreal.EditorAssetLibrary.make_directory(path)


def create_or_load_blueprint(asset_tools, name, parent_class_path):
    asset_path = f"{BLUEPRINT_DIR}/{name}"
    parent_class = unreal.load_class(None, parent_class_path)
    if not parent_class:
        raise RuntimeError(f"Parent class not found: {parent_class_path}")

    if unreal.EditorAssetLibrary.does_asset_exist(asset_path):
        blueprint = unreal.EditorAssetLibrary.load_asset(asset_path)
    else:
        factory = unreal.BlueprintFactory()
        factory.set_editor_property("parent_class", parent_class)
        blueprint = asset_tools.create_asset(name, BLUEPRINT_DIR, None, factory)

    if not blueprint:
        raise RuntimeError(f"Blueprint was not created: {asset_path}")

    unreal.EditorAssetLibrary.save_loaded_asset(blueprint)
    return blueprint


def main():
    ensure_directory(BLUEPRINT_DIR)
    asset_tools = unreal.AssetToolsHelpers.get_asset_tools()

    for name, parent_class_path in BLUEPRINTS:
        create_or_load_blueprint(asset_tools, name, parent_class_path)

    unreal.log("Course blueprints were created.")


main()
