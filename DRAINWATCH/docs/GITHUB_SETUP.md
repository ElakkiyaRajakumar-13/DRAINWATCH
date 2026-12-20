# GitHub Repository Guide

This repository keeps the project inside the DRAINWATCH/ folder. The repository-level README links to the detailed project README, source, report, and supporting documents.

## Repository layout

    DRAINWATCH/
    ├── README.md
    └── DRAINWATCH/
        ├── README.md
        ├── LICENSE
        ├── DrainWatch_Report.pdf
        ├── src/DrainWatch.ino
        ├── hardware/CONNECTIONS.md
        ├── docs/
        │   ├── CODE_REVIEW.md
        │   ├── FUTURE_SCOPE.md
        │   ├── GITHUB_SETUP.md
        │   ├── METHODOLOGY.md
        │   └── TESTING.md
        └── images/
            ├── project-team-work.jpg
            └── prototype-setup.jpg

## Edit files on GitHub

1. Open the repository on GitHub.
2. Navigate to the file you want to edit.
3. Select the pencil icon (Edit this file) when available.
4. Make the changes and preview the Markdown.
5. Select Commit changes.
6. Use a short, meaningful commit message, such as docs: improve project setup guide.

## Add a new file

1. Open the folder where the file belongs.
2. Select Add file → Create new file.
3. Enter the path, for example DRAINWATCH/docs/NEW_DOCUMENT.md.
4. Add the content and commit the change.

## Upload photographs or other assets

1. Open DRAINWATCH/images/.
2. Select Add file → Upload files.
3. Choose clear project photographs that belong to your team.
4. Use descriptive lowercase filenames, such as prototype-front-view.jpg.
5. Commit the upload.
6. Link images in Markdown with a relative path, for example ![Prototype](images/prototype-front-view.jpg).

## Suggested commit messages

- docs: improve project README
- docs: add code review and setup guide
- fix: calibrate danger threshold — use only after changing and testing the source code
- test: document sensor readings — use only after recording actual tests

## Before submission

- [ ] README explains the problem, working principle, components, pin connections, setup, limitations, and team.
- [ ] Arduino sketch compiles in the selected Arduino IDE version.
- [ ] Board and serial port are selected correctly.
- [ ] Both sensors are tested individually.
- [ ] Normal, warning, danger, and sensor-error states are demonstrated and recorded.
- [ ] The danger threshold is positive, calibrated, and verified before claiming the red alert works.
- [ ] Report names, roll numbers, department, guide, and HoD details are checked against official records.
- [ ] Images are genuine project photographs and display correctly.
- [ ] No passwords, API keys, personal access tokens, or private credentials are committed.
- [ ] Repository visibility is set as intended for evaluation.

## Important

Do not describe proposed tests as completed tests. Do not claim that the prototype detects the exact cause of a blockage or is suitable for real-world deployment unless those capabilities have been independently implemented and validated.
