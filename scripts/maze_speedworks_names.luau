-- Item and page names for MazeSpeedworks.asi, set through VISE's text hook. Only needed when another mod
-- keeps the names MazeSpeedworks.asi sets through ViceHook from showing.
local LABELS = {
    [0xD1203704] = "Body Armour, Stage 1",
    [0xD1203705] = "Body Armour, Stage 2",
    [0xD1203706] = "Body Armour, Stage 3",
    [0xD1203707] = "Body Armour, Stage 4",
    [0xD1203708] = "Bulletproof Tyres",
    [0xD1203709] = "Bulletproof Glass",
    [0xD120370A] = "4-Piston Calipers, Style 1, +20% Force",
    [0xD120370B] = "4-Piston Calipers, Style 2, +30% Force",
    [0xD120370C] = "4-Piston Calipers, Style 3, +40% Force",
    [0xD120370D] = "6-Piston Calipers, Style 1, +50% Force",
    [0xD120370E] = "6-Piston Calipers, Style 2, +60% Force",
    [0xD120370F] = "6-Piston Calipers, Style 3, +70% Force",
    [0xD1203710] = "Front 40%, Rear 60%",
    [0xD1203711] = "Front 45%, Rear 55%",
    [0xD1203712] = "Front 50%, Rear 50%",
    [0xD1203713] = "Front 55%, Rear 45%",
    [0xD1203714] = "Front 60%, Rear 40%",
    [0xD1203715] = "Front 65%, Rear 35%",
    [0xD1203716] = "Front 70%, Rear 30%",
    [0xD1203717] = "Front 75%, Rear 25%",
    [0xD1203718] = "Weight Reduction, -5%",
    [0xD1203719] = "Weight Reduction, -10%",
    [0xD120371A] = "Weight Reduction, -15%",
    [0xD120371B] = "Weight Reduction, -20%",
    [0xD120371C] = "Weight Reduction, -25%",
    [0xD120371D] = "Sport Compound, +8% Grip",
    [0xD120371E] = "Semi-Slick Compound, +16% Grip",
    [0xD120371F] = "Race Compound, +25% Grip",
    [0xD1203720] = "Ride Height -3 cm",
    [0xD1203721] = "Ride Height -5 cm",
    [0xD1203722] = "Ride Height -8 cm",
    [0xD1203723] = "Ride Height -12 cm",
    [0xD1203724] = "Ride Height -16 cm",
    [0xD1203725] = "Ride Height -20 cm",
    [0xD1203726] = "Ride Height +4 cm",
    [0xD1203727] = "Ride Height +8 cm",
    [0xD1203728] = "Ride Height +12 cm",
    [0xD1203729] = "Ride Height +20 cm",
    [0xD120372A] = "Sport Suspension, +15% Stiffness",
    [0xD120372B] = "Firm Suspension, +30% Stiffness",
    [0xD120372C] = "Race Suspension, +50% Stiffness",
    [0xD120372D] = "Nitrous Tank x2",
    [0xD120372E] = "Nitrous Tank x3",
    [0xD120372F] = "Nitrous Tank x4",
    [0xD1203730] = "Wheels -5 cm",
    [0xD1203731] = "Wheels -2.5 cm",
    [0xD1203732] = "Wheels +2.5 cm",
    [0xD1203733] = "Wheels +5 cm",
    [0xD1203734] = "Wheels +7.5 cm",
    [0xD1203735] = "Wheels +10 cm",
    [0xD1203736] = "Wheels +15 cm",
    [0xD1203737] = "Wheel Width -3 cm",
    [0xD1203738] = "Wheel Width +3 cm",
    [0xD1203739] = "Wheel Width +6 cm",
    [0xD120373A] = "Wheel Width +9 cm",
    [0xD120373B] = "Wheel Width +12 cm",
    [0xD120373C] = "Camber -3",
    [0xD120373D] = "Camber -6",
    [0xD120373E] = "Camber -12",
    [0xD120373F] = "Camber -18",
    [0xD1203740] = "Camber +3",
    [0xD1203741] = "Camber +6",
    [0xD1203742] = "Camber +12",
    [0xD1203743] = "Track Width -2 cm",
    [0xD1203744] = "Track Width +2 cm",
    [0xD1203745] = "Track Width +4 cm",
    [0xD1203746] = "Track Width +6 cm",
    [0xD1203747] = "Track Width +8 cm",
    [0xD1203748] = "Track Width +10 cm",
    [0x95429471] = "Body Armour",
    [0x7521819C] = "Strengthens the body, chassis and engine. Stage 1 takes about 25% less damage, stage 4 at least 80% less.",
    [0x050037E5] = "No Armour",
    [0xCEE5615B] = "Bulletproof Tyres",
    [0x7E85376D] = "Tyres that bullets can't burst.",
    [0x349CA323] = "Standard Tyres",
    [0x085C1812] = "Bulletproof Glass",
    [0x21886CD1] = "Windows that stop bullets.",
    [0x6F5AF634] = "Standard Glass",
    [0x6E55BD71] = "Brakes & Calipers",
    [0xE5D96296] = "Bigger calipers behind the rims and stronger braking. Works best with grippy tyres.",
    [0xD3691BAE] = "Stock Brakes",
    [0x4F5AD09E] = "Brake Balance",
    [0x11C0A03A] = "How much of the braking goes to the front wheels. Less at the front makes the rear slide more easily.",
    [0xF5354615] = "Stock Balance",
    [0xBD925595] = "Weight Reduction",
    [0xCB17876C] = "A lighter car pulls away and turns faster, but is easier to push around.",
    [0x45BCE086] = "Stock Weight",
    [0xD48805F7] = "Tyre Grip",
    [0x947BE72C] = "Tyre compound: shorter braking and faster corners.",
    [0x5A487864] = "Stock Compound",
    [0x482EB285] = "Ride Height",
    [0x3124B544] = "Lowering also makes the suspension stiffer. Raising keeps the stock stiffness.",
    [0x211FA264] = "Stock Height",
    [0x0C6C027B] = "Suspension Stiffness",
    [0x7D7E9221] = "Stiffer springs and dampers: less body roll, a rougher ride on bumps.",
    [0xACD6082B] = "Stock Stiffness",
    [0x7489FE57] = "Nitrous Tank",
    [0x2B65B77F] = "More nitrous per fill. The car needs nitrous fitted.",
    [0x98A3EBB4] = "Stock Tank",
    [0x8DABE62D] = "Overall Wheel Size",
    [0xB82B1556] = "Bigger or smaller wheels. The biggest may clip the arches.",
    [0xE67CB325] = "Stock Size",
    [0xC5E8AE13] = "Wheel Width",
    [0x713A66F5] = "How wide the wheels are. Mostly looks.",
    [0x413BC08C] = "Stock Width",
    [0x5DA08FDD] = "Wheel Camber",
    [0xCA26D7EC] = "How far the wheels lean. Mostly looks.",
    [0x8189D90E] = "Stock Camber",
    [0x1A3B44D6] = "Track Width",
    [0x591B8B50] = "Wheels pushed out or tucked into the arches.",
    [0x46BBEEDA] = "Stock Track",
    [0x32798194] = "Wheels & Tyres",
    [0xA3C1A86A] = "Protection",
}

-- vise.gameui.text_override also takes labels the game has no text for, which
-- VISE::_SET_TEXT_LABEL refuses. The first set of a label has to run in a tick.
local ui = vise.gameui
local wait, tries, ours = 3, 0, {}
vise.on_tick(function(dt)
    if tries >= 6 then return end
    wait -= dt
    if wait > 0 then return end
    wait, tries = 10, tries + 1
    if not (ui and ui.text_override) then
        vise.log("maze_speedworks_names: this VISE has no text_override")
        tries = 6
        return
    end
    local set, left, err = 0, 0, nil
    for label, text in LABELS do
        if not ours[label] then
            local ok, done, why = pcall(ui.text_override, label, text)
            if ok and done then
                ours[label] = true
                set += 1
            else
                left += 1
                err = tostring(if ok then why else done)
            end
        end
    end
    vise.log(string.format("maze_speedworks_names: try %d: %d names set, %d refused%s", tries, set, left,
        if err then " (" .. err .. ")" else ""))
    if left == 0 then tries = 6 end
end)

vise.on_unload(function()
    if not (ui and ui.text_clear) then return end
    for label in ours do pcall(ui.text_clear, label) end
end)
