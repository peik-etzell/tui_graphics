{
  description = "Devshell";
  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs =
    { nixpkgs, flake-utils, ... }:
    flake-utils.lib.eachDefaultSystem (
      system:
      let
        pkgs = import nixpkgs { inherit system; };
      in
      {
        devShells.default = pkgs.mkShell {
          nativeBuildInputs = with pkgs; [
            gnumake
            mold-wrapped
            pkg-config
          ];
          hardeningDisable = [ "fortify" ];

          LDFLAGS = "-fuse-ld=mold";

          shellHook = ''
            export GNUMAKEFLAGS="--shuffle -j$(nproc --all) --no-print-directory"
          '';
        };
      }
    );
}
