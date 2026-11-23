-- Marduk (alt) greyscale + the two lazygit accents (see lazygit/config.yml):
--   ember  #e78a43  Bathory accent    → errors, removals, literal values
--   green  #ddeecc  Gorgoroth accent  → strings, additions
-- The base stays monochrome; accents only land on small, recurring tokens.
local ember = "#e78a43"
local green = "#ddeecc"

return {
	"metalelf0/black-metal-theme-neovim",
	lazy = false,
	priority = 1000,
	config = function()
		require("black-metal").setup({
			theme = "marduk",
			variant = "dark",
			alt_bg = true,
			transparent = true,
			plain_float = true,
			cursorline_gutter = false,
			code_style = {
				comments = "italic",
			},
			colors = {
				dark = {
					type = "#8f9a95",
					func = "#c8c8c8",
					keyword = "#b4b4b4",
					constant = "#cccccc",
					property = "#dcdcdc",
					operator = "#b3b1ba",

					-- accents
					string = green,
					number = ember,
					diag_red = ember,
					diag_green = green,
				},
			},
			highlights = {
				["@lsp.type.readonly"] = { fmt = "none" },
				["@lsp.mod.readonly"] = { fmt = "none" },

				-- nil / None / null / undefined match true/false
				["@constant.builtin"] = { fg = "$number" },

				-- diff backgrounds match lazygit's delta (plus/minus styles)
				DiffAdd = { bg = "#1c2416" },
				DiffDelete = { fg = ember, bg = "#2e170f" },
				DiffChange = { bg = "#161a20" },
				DiffText = { fg = "$fg", bg = "#213035" },

				DiagnosticDeprecated = { sp = ember, fmt = "strikethrough" },
			},
		})
		require("black-metal").load()
	end,
}
