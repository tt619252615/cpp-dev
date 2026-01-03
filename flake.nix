{
  description = "C++ click-server - HTTP service with click counting";

  inputs = {
    nixpkgs.url = "github:NixOS/nixpkgs/nixos-unstable";
    flake-utils.url = "github:numtide/flake-utils";
  };

  outputs = { self, nixpkgs, flake-utils }:
    flake-utils.lib.eachDefaultSystem (system:
      let
        pkgs = import nixpkgs { inherit system; };
        click-server = pkgs.callPackage ./nix/exported.nix { };
      in {
        packages = {
          default = click-server;
          click-server = click-server;
        };

        apps.default = {
          type = "app";
          program = "${click-server}/bin/click-server";
        };

        devShells.default = pkgs.callPackage ./nix/development.nix { };
      });
}
