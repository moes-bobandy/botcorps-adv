# rev6.3 MOCK ONLY (not firmware, not a bin): CONTROLbot EXT plate band 8 -> 16 px

Built on rev6.2 (9f2bd9c4). One change: the even grey plate band around the face is 16 px on every side, and the 20 face leads moved out to the new plate edge.

## Geometry
Face unchanged: 148 px, x86-233 y46-193, centered (160,120). Bezel 1 px (90,97,107) x85-234 y45-194.
Plate: x69-250 y29-210 = 182x182, colour (107,117,132). Band from bezel to plate edge = 16/16/16/16.
The suggested 180x180 at x70-249 y30-209 would be a 15 px band (30 to 44 = 15 rows), so it was adjusted by 1 px on each side to 182x182.

## Leads
Same size (5x2 left/right, 2x5 top/bottom), 5 per side, pitch 25, same CONTROLbot colour-UI ink as rev6.2 (pins_color.txt). Outer end 3 px inside the plate edge (same margin as rev6.2).
top y32-36, bottom y203-207, left x72-76, right x243-247.

## Overlap
The new plate overlaps the chip row (chip row x62-256 y207-227): x69-250 y207-210 = 4 rows x 182 columns = 728 px, all changed from rev6.2 (plate drawn on top; nothing was moved or shrunk). Of those, 10 px on row y207 (5 bottom leads x 2 px) are bottom-lead ink, so the bottom leads' outer row sits on the chip row's top row. The rest of the chip row (y211-227) is unchanged.
No overlap with the banner (banner ends y23, plate starts y29; 5 black rows between). No overlap with the side pin columns.
