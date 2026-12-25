"""Run in the Unreal Editor with L_Rampe open. All distances are centimetres."""

import unreal


def check_ramp():
    world = unreal.get_editor_subsystem(unreal.UnrealEditorSubsystem).get_editor_world()
    assert world.get_path_name() == "/Game/Maps/L_Rampe.L_Rampe", world.get_path_name()
    mode = unreal.load_asset("/Game/Core/BP_NachtschichtGameMode")
    assert isinstance(unreal.get_default_object(mode.generated_class()), unreal.NachtschichtGameMode)

    def trace(start, end):
        hit = unreal.SystemLibrary.line_trace_single(
            world, unreal.Vector(*start), unreal.Vector(*end),
            unreal.TraceTypeQuery.ECC_VISIBILITY, False, [], unreal.DrawDebugTrace.NONE, True,
        )
        assert hit, f"No hit between {start} and {end}"
        # Unreal 5.9 exposes the impact point and actor through Break Hit Result.
        fields = hit.to_tuple()
        return fields[5], fields[9].get_actor_label()

    def check_height(x, y, expected):
        point, actor = trace((x, y, 3000), (x, y, -2200))
        assert abs(point.z - expected) < 2, f"{actor} at ({x}, {y}) has Z={point.z}, expected {expected}"

    # The ramp rises eight metres over a horizontal distance of 24 metres.
    for y in range(-1500, 1150, 50):
        check_height(280, y, min(800, max(0, (y + 1400) / 3)))

    # Both legs of the walkway, including the transitions to the plateaus.
    for x in range(1200, 3201, 50):
        check_height(x, 2220, 800)
    for y in range(-1400, 2251, 50):
        check_height(3210, y, 800)

    _, target = trace((3040, -1780, 960), (0, 2680, 1280))
    assert target.startswith("NS_Kern_"), f"View of core blocked by {target}"
    _, obstacle = trace((1600, -2160, 165), (-350, -2160, 165))
    assert obstacle == "NS_Felsrippe", f"Expected rock cover, hit {obstacle}"
    unreal.log("Nachtschicht: L_Rampe passed height and visibility checks.")


check_ramp()
