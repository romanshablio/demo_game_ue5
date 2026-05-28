import unreal


def load_class(path):
    cls = unreal.load_class(None, path)
    if not cls:
        raise RuntimeError("Class not found: " + path)
    return cls


def set_game_mode(map_path, class_path):
    unreal.EditorLevelLibrary.load_level(map_path)
    world = unreal.EditorLevelLibrary.get_editor_world()
    world.get_world_settings().set_editor_property("default_game_mode", load_class(class_path))
    unreal.EditorLevelLibrary.save_current_level()


set_game_mode("/Game/Maps/L_MainMenu", "/Script/CoursePrototype.CPMainMenuGameMode")
set_game_mode("/Game/Maps/L_GameLevel", "/Script/CoursePrototype.CPGameMode")
unreal.log("Map game modes were updated.")
