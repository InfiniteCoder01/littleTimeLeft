const std = @import("std");
const zcc = @import("compile_commands");

pub fn build(b: *std.Build) void {
    const target = b.standardTargetOptions(.{});
    const optimize = b.standardOptimizeOption(.{});
    var targets: std.ArrayList(*std.Build.Step.Compile) = .empty;

    const exe = b.addExecutable(.{
        .name = "littleTimeLeft",
        .root_module = b.createModule(.{
            .target = target,
            .optimize = optimize,
            .link_libc = true,
            .link_libcpp = true,
        }),
    });

    exe.root_module.addIncludePath(b.path("src"));
    exe.root_module.addCSourceFiles(.{
        .files = &.{
            "src/main.cpp",
            "src/level.cpp",
            "src/entity/entity.cpp",
            "src/entity/player.cpp",
            "src/entity/bullet.cpp",
            "src/entity/enemy.cpp",
        },
    });

    exe.root_module.linkLibrary(b.dependency("raylib_zig", .{
        .target = target,
        .optimize = optimize,
    }).artifact("raylib"));

    b.installArtifact(exe);
    targets.append(b.allocator, exe) catch @panic("OOM");

    const run_cmd = b.addRunArtifact(exe);
    b.step("run", "Run the app").dependOn(&run_cmd.step);
    run_cmd.step.dependOn(b.getInstallStep());
    if (b.args) |args| {
        run_cmd.addArgs(args);
    }

    const targetsSlice = targets.toOwnedSlice(b.allocator) catch @panic("OOM");
    const buildStep = zcc.createStep(b, "cdb", targetsSlice);
    for (targetsSlice) |target0| buildStep.dependOn(&target0.step);
}
